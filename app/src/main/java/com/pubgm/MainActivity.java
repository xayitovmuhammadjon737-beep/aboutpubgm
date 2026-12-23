package com.pubgm;

import android.app.Activity;
import android.os.Bundle;
import android.util.Log;

// УДАЛИ СТРОКУ: import com.kuroyama.nino.AntiCrash; 
// Она больше не нужна, так как классы в одном пакете.

public class MainActivity extends Activity {

    @Override
    protected void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);
        
        try {
            // Теперь компилятор увидит AntiCrash без ошибок
            AntiCrash.init();
            Log.i("ANTI_CRASH", "Anti-Crash protection enabled!");

            BypassLoader.copyAssetsToFiles(this, "libUE4_orig.so");
            BypassLoader.copyAssetsToFiles(this, "libanogs_orig.so");
            BypassLoader.copyAssetsToFiles(this, "libNetVerify_orig.so");
            BypassLoader.copyAssetsToFiles(this, "libTData_orig.so");

            BypassLoader.start(this);
            
            Log.i("BYPASS", "Bypass successfully initialized!");
            
        } catch (Exception e) {
            Log.e("BYPASS", "Error: " + e.getMessage());
        }
    }
}

