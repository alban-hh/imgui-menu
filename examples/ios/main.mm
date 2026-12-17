#import "MenuController.h"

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
