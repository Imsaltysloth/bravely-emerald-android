package org.bravely.emerald;

import android.util.Log;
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
