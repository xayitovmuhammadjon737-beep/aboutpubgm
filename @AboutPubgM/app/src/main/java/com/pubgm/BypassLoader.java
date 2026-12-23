package com.pubgm;

import android.content.Context;
import android.util.Log;
import java.io.File;
import java.io.FileOutputStream;
import java.io.IOException;
import java.io.InputStream;

public class BypassLoader {

    static {
        try {
            System.loadLibrary("Bypass");
        } catch (UnsatisfiedLinkError e) {
            Log.e("BYPASS", "Library not found: " + e.getMessage());
        }
    }

    public static native void initStealthNative(String path);

    public static void start(Context context) {
        String filesDir = context.getFilesDir().getAbsolutePath();
        initStealthNative(filesDir);
    }

    public static void copyAssetsToFiles(Context context, String fileName) {
        File file = new File(context.getFilesDir(), fileName);
        if (file.exists()) return;

        InputStream is = null;
        FileOutputStream os = null;
        try {
            is = context.getAssets().open(fileName);
            os = new FileOutputStream(file);
            byte[] buffer = new byte[1024];
            int byteRead;
            while ((byteRead = is.read(buffer)) != -1) {
                os.write(buffer, 0, byteRead);
            }
            file.setExecutable(true);
        } catch (Exception e) {
            Log.e("BYPASS", "Copy error: " + e.getMessage());
        } finally {
            // Закрываем потоки вручную, чтобы не было ошибок старой Java
            try {
                if (is != null) is.close();
                if (os != null) os.close();
            } catch (IOException e) {
                e.printStackTrace();
            }
        }
    }
}
