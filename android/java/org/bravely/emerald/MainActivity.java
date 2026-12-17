package org.bravely.emerald;

import android.os.Bundle;
import android.util.Log;
import android.view.SurfaceHolder;
import android.view.WindowManager;
import java.io.BufferedReader;
import java.io.File;
import java.io.FileReader;
import android.widget.Toast;
import org.libsdl.app.SDL;
import org.libsdl.app.SDLActivity;

/**
 * SDL activity for Bravely Emerald.
 *
 * libmain.so (the game) must live below 4 GB because the game's scripts hold 4-byte addresses, so
 * it is not loaded through System.loadLibrary: liblauncher.so loads it into a reserved low address
 * range first (android/launcher/launcher.c). SDL later finds it already loaded.
 */
public class MainActivity extends SDLActivity {
    private static native String nativeLoadGame(String path);


    // Power and speed options, read from performance.txt in the app's files folder
    // (Android/data/org.bravely.emerald/files/performance.txt), one "key=value" per line:
    //   refresh=60      display refresh rate while playing (the game runs at 60 Hz, so 60 is the cheap choice;
    //                   use 120 or 0 to leave the panel at its own rate)
    //   scale=1.0       render size as a fraction of the screen (0.667 = 720p on a 1080p screen); the
    //                   system scales it up. Smaller is cheaper and cooler.
    //   sustained=1     ask Android for steady clocks instead of short bursts (less heat, fewer throttle dips)
    private float optRefresh = 60f;
    private float optScale = 1.0f;
    private boolean optSustained = true;

    private void readOptions() {
        File dir = getExternalFilesDir(null);
        if (dir == null) return;
        File f = new File(dir, "performance.txt");
        if (!f.exists()) return;
        try (BufferedReader r = new BufferedReader(new FileReader(f))) {
            String line;
            while ((line = r.readLine()) != null) {
                String[] kv = line.trim().split("=", 2);
                if (kv.length != 2) continue;
                try {
                    if (kv[0].equals("refresh")) optRefresh = Float.parseFloat(kv[1]);
                    else if (kv[0].equals("scale")) optScale = Math.max(0.5f, Math.min(1.0f, Float.parseFloat(kv[1])));
                    else if (kv[0].equals("sustained")) optSustained = !kv[1].trim().equals("0");
                } catch (NumberFormatException e) {
                    Log.w("BravelyEmerald", "performance.txt: bad value in: " + line);
                }
            }
        } catch (Exception e) {
            Log.w("BravelyEmerald", "performance.txt: " + e);
        }
    }

    @Override
    protected void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);
        readOptions();
        Log.i("BravelyEmerald", "options: refresh=" + optRefresh + " scale=" + optScale + " sustained=" + optSustained);
        if (optRefresh > 0f) {
            WindowManager.LayoutParams lp = getWindow().getAttributes();
            lp.preferredRefreshRate = optRefresh;
            getWindow().setAttributes(lp);
        }
        if (optSustained) {
            try {
                getWindow().setSustainedPerformanceMode(true);
            } catch (Throwable t) {
                Log.w("BravelyEmerald", "sustained performance mode: " + t);
            }
        }
        if (optScale < 0.999f) {
            final SurfaceHolder holder = mSurface.getHolder();
            int w = getResources().getDisplayMetrics().widthPixels;
            int h = getResources().getDisplayMetrics().heightPixels;
            int fw = Math.round(Math.max(w, h) * optScale), fh = Math.round(Math.min(w, h) * optScale);
            Log.i("BravelyEmerald", "fixed surface size " + fw + "x" + fh);
            holder.setFixedSize(fw, fh);
        }
    }

    @Override
    protected String[] getLibraries() {
        return new String[] { "SDL2", "main" };
    }

    @Override
    public void loadLibraries() {
        SDL.loadLibrary("SDL2", this);
        System.loadLibrary("launcher");
        String error = nativeLoadGame(getApplicationInfo().nativeLibraryDir + "/libmain.so");
        if (error != null) {
            Log.e("BravelyEmerald", "cannot start: " + error);
            final String message = error;
            runOnUiThread(() -> Toast.makeText(this, "Cannot start: " + message, Toast.LENGTH_LONG).show());
            throw new UnsatisfiedLinkError(error);
        }
    }
}
