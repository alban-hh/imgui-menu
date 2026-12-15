#import <Metal/Metal.h>
#import <MetalKit/MetalKit.h>
#import <QuartzCore/QuartzCore.h>
#import <UIKit/UIKit.h>

#include <algorithm>
#include <cfloat>
#include <imgui_impl_metal.h>
#include <shell/menu.hpp>

@interface MenuController : UIViewController <MTKViewDelegate>
@end

@implementation MenuController {
    id<MTLCommandQueue> _queue;
    ImGuiContext* _context;
    CFTimeInterval _lastFrame;
    shell::Menu _menu;
}

- (void)loadView {
    id<MTLDevice> device = MTLCreateSystemDefaultDevice();
    _queue = [device newCommandQueue];
    if (!_queue) {
        UILabel* message = [UILabel new];
        message.text = @"Metal is unavailable on this device.";
        message.textAlignment = NSTextAlignmentCenter;
        message.backgroundColor = UIColor.systemBackgroundColor;
        self.view = message;
        return;
    }

    MTKView* canvas = [[MTKView alloc] initWithFrame:CGRectZero device:device];
    canvas.clearColor = MTLClearColorMake(16.0 / 255, 17.0 / 255, 19.0 / 255, 1);
    canvas.multipleTouchEnabled = NO;
    canvas.delegate = self;
    self.view = canvas;
}

- (BOOL)prefersStatusBarHidden {
    return YES;
}

- (void)dealloc {
    if (_context) {
        ImGui::SetCurrentContext(_context);
        ImGui_ImplMetal_Shutdown();
        ImGui::DestroyContext(_context);
    }
}

- (void)mtkView:(MTKView*)view drawableSizeWillChange:(CGSize)size {
    _lastFrame = 0;
}

- (void)drawInMTKView:(MTKView*)view {
    const CGSize size = view.bounds.size;
    MTLRenderPassDescriptor* pass = view.currentRenderPassDescriptor;
    id<CAMetalDrawable> drawable = view.currentDrawable;
    if (!pass || !drawable || size.width <= 0 || size.height <= 0) return;

    const ImVec2 scale(drawable.texture.width / size.width, drawable.texture.height / size.height);
    if (!_context) {
        IMGUI_CHECKVERSION();
        _context = ImGui::CreateContext();
        ImGui::SetCurrentContext(_context);
        ImGui::GetIO().IniFilename = nullptr;
        ImGui::GetIO().DisplayFramebufferScale = scale;
        shell::setup();
        ImGui_ImplMetal_Init(view.device);
    }

    ImGui::SetCurrentContext(_context);
    ImGuiIO& io = ImGui::GetIO();
    io.DisplaySize = ImVec2(size.width, size.height);
    io.DisplayFramebufferScale = scale;
    const CFTimeInterval now = CACurrentMediaTime();
    io.DeltaTime = _lastFrame ? std::clamp(now - _lastFrame, 0.001, 0.1) : 1.f / 60.f;
    _lastFrame = now;

    ImGui_ImplMetal_NewFrame(pass);
    ImGui::NewFrame();
    const UIEdgeInsets insets = view.safeAreaInsets;
    _menu.draw(ImVec2(insets.left, insets.top), ImVec2(insets.right, insets.bottom));
    ImGui::Render();

    id<MTLCommandBuffer> commands = [_queue commandBuffer];
    id<MTLRenderCommandEncoder> encoder = [commands renderCommandEncoderWithDescriptor:pass];
    ImGui_ImplMetal_RenderDrawData(ImGui::GetDrawData(), commands, encoder);
    [encoder endEncoding];
    [commands presentDrawable:drawable];
    [commands commit];
}

- (void)handleTouch:(UITouch*)touch {
    if (!_context) return;
    ImGui::SetCurrentContext(_context);
    ImGuiIO& io = ImGui::GetIO();
    io.AddMouseSourceEvent(ImGuiMouseSource_TouchScreen);
    if (touch.phase == UITouchPhaseCancelled) {
        io.AddMousePosEvent(-FLT_MAX, -FLT_MAX);
        io.AddMouseButtonEvent(0, false);
        return;
    }
    const CGPoint point = [touch locationInView:self.view];
    io.AddMousePosEvent(point.x, point.y);
    if (touch.phase == UITouchPhaseBegan) io.AddMouseButtonEvent(0, true);
    if (touch.phase == UITouchPhaseEnded) {
        io.AddMouseButtonEvent(0, false);
        io.AddMousePosEvent(-FLT_MAX, -FLT_MAX);
    }
}

- (void)touchesBegan:(NSSet<UITouch*>*)touches withEvent:(UIEvent*)event {
    [self handleTouch:touches.anyObject];
}

- (void)touchesMoved:(NSSet<UITouch*>*)touches withEvent:(UIEvent*)event {
    [self handleTouch:touches.anyObject];
}

- (void)touchesEnded:(NSSet<UITouch*>*)touches withEvent:(UIEvent*)event {
    [self handleTouch:touches.anyObject];
}

- (void)touchesCancelled:(NSSet<UITouch*>*)touches withEvent:(UIEvent*)event {
    [self handleTouch:touches.anyObject];
}

@end

@interface MenuSceneDelegate : UIResponder <UIWindowSceneDelegate>
@property(nonatomic, strong) UIWindow* window;
@end

@implementation MenuSceneDelegate

- (void)scene:(UIScene*)scene willConnectToSession:(UISceneSession*)session
      options:(UISceneConnectionOptions*)options {
    self.window = [[UIWindow alloc] initWithWindowScene:(UIWindowScene*)scene];
    self.window.rootViewController = [MenuController new];
    [self.window makeKeyAndVisible];
}

@end

@interface MenuAppDelegate : UIResponder <UIApplicationDelegate>
@end

@implementation MenuAppDelegate
@end

int main(int argc, char* argv[]) {
    @autoreleasepool {
        return UIApplicationMain(argc, argv, nil, NSStringFromClass(MenuAppDelegate.class));
    }
}
