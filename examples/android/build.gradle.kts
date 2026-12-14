plugins {
    id("com.android.application") version "9.1.1"
}

android {
    namespace = "gg.banesito.menushell"
    compileSdk = 36
    ndkVersion = "27.2.12479018"

    defaultConfig {
        minSdk = 24
        targetSdk = 36
        versionCode = 1
        versionName = "1.0"

        externalNativeBuild {
            cmake {
                arguments += "-DANDROID_SUPPORT_FLEXIBLE_PAGE_SIZES=ON"
                providers.gradleProperty("imguiDir").orNull?.let {
                    arguments += "-DIMGUI_DIR=$it"
                }
            }
        }
    }

    externalNativeBuild {
        cmake {
            path = file("CMakeLists.txt")
            version = "3.22.1"
        }
    }
}
