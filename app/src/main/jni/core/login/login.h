#pragma once

#include <string>

namespace Auth {

    enum class State {
        Idle = 0,     
        Connecting,   
        Verifying,    
        Success,      
        Failed        
    };

    void Initialize();

    bool Login(const std::string& licenseKey, bool rememberKey);

    void Logout();

    State       GetState();
    bool        IsBusy();       
    bool        IsLoggedIn();    
    std::string GetMessage();    
    std::string GetUsername();   
    std::string GetExpiry();     

    std::string GetSavedKey();
    void        SaveKey(const std::string& key);
    void        ClearSavedKey();

}                  
