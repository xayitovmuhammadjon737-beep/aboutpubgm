package com.pubgm; // Обязательно этот пакет!

import android.util.Log;

public class AntiCrash {
    static {
        try {
            System.loadLibrary("Bypass");
            Log.i("AntiCrash_Java", "Native library loaded successfully.");
        } catch (UnsatisfiedLinkError e) {
            Log.e("AntiCrash_Java", "Library not found!");
        }
    }

    public static native void init();
}

