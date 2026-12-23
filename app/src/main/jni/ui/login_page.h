#pragma once

namespace UI {

    class LoginPage {
    public:
        static void Init();
        static void Shutdown();
        static void Draw();
        static bool IsLoggedIn();
    };

}                
