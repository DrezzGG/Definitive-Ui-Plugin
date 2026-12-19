package com.drezz.pojavcontrol;

import android.app.Activity;
import android.content.Intent;
import android.net.Uri;
import android.os.Bundle;
import android.provider.Settings;
import android.view.View;
import android.widget.Button;
import android.widget.LinearLayout;
import android.widget.ScrollView;
import android.widget.TextView;
import android.widget.Toast;
import org.json.JSONObject;
import java.io.InputStream;
import java.io.OutputStream;
import java.nio.charset.StandardCharsets;

public class MainActivity extends Activity {
    private LinearLayout root;
    private static final String PREFS = "layout_store";
    private static final String JSON_KEY = "layout_v8";
    private static final String DEFAULT_JSON = "{\n  \"version\": 8,\n  \"scaledAt\": 100.0,\n  \"mControlDataList\": [],\n  \"mDrawerDataList\": [],\n  \"mJoystickDataList\": []\n}";

    @Override protected void onCreate(Bundle state) {
        super.onCreate(state);
        getWindow().setStatusBarColor(0xFF10141D);
        getWindow().setNavigationBarColor(0xFF10141D);
        buildUi();
    }

    private void buildUi() {
        ScrollView scroll = new ScrollView(this);
        root = new LinearLayout(this);
        root.setOrientation(LinearLayout.VERTICAL);
        root.setPadding(dp(22), dp(28), dp(22), dp(24));
        root.setBackgroundColor(0xFF10141D);
        scroll.addView(root);
        setContentView(scroll);

        TextView title = text("POJAV CONTROL", 26, 0xFFFFFFFF);
        title.setTypeface(null, 1);
        root.addView(title);
        TextView subtitle = text("Virtual mouse • touch controls • Pojav JSON v8", 13, 0xFF9EADBF);
        LinearLayout.LayoutParams sub = params(-1, -2); sub.topMargin = dp(7); root.addView(subtitle, sub);

        section("CONTROL CENTER");
        addButton("Enable overlay permission", v -> {
            if (!Settings.canDrawOverlays(this)) {
                Intent i = new Intent(Settings.ACTION_MANAGE_OVERLAY_PERMISSION, Uri.parse("package:" + getPackageName()));
                startActivity(i);
            } else toast("Overlay permission already enabled");
        });
        addButton("Enable accessibility gestures", v -> startActivity(new Intent(Settings.ACTION_ACCESSIBILITY_SETTINGS)));
        addButton("Start floating controls", v -> {
            if (!Settings.canDrawOverlays(this)) {
                toast("Enable overlay permission first");
                startActivity(new Intent(Settings.ACTION_MANAGE_OVERLAY_PERMISSION, Uri.parse("package:" + getPackageName())));
                return;
            }
            startForegroundService(new Intent(this, OverlayService.class));
            toast("Floating controls started");
        });
        addButton("Stop floating controls", v -> stopService(new Intent(this, OverlayService.class)));

        section("POJAV LAYOUT");
        addButton("Import Pojav JSON v8", v -> {
            Intent i = new Intent(Intent.ACTION_OPEN_DOCUMENT);
            i.setType("application/json");
            i.addCategory(Intent.CATEGORY_OPENABLE);
            startActivityForResult(i, 71);
        });
        addButton("Export current JSON", v -> {
            Intent i = new Intent(Intent.ACTION_CREATE_DOCUMENT);
            i.setType("application/json");
            i.putExtra(Intent.EXTRA_TITLE, "pojav-control-layout.json");
            startActivityForResult(i, 72);
        });
        TextView note = text("Input note: AccessibilityService can dispatch touch taps and swipes. It cannot inject real keyboard key events into every game. Imported Pojav keycodes are preserved as JSON data; full game-key support needs a compatible Pojav/game integration.", 12, 0xFFFFC66D);
        LinearLayout.LayoutParams n = params(-1, -2); n.topMargin = dp(18); root.addView(note, n);

        section("APP INFO");
        root.addView(text("Version 0.1.0 • Android 8.0+ • ARM 32/64 via universal APK", 12, 0xFF9EADBF));
    }

    @Override protected void onActivityResult(int requestCode, int resultCode, Intent data) {
        super.onActivityResult(requestCode, resultCode, data);
        if (resultCode != RESULT_OK || data == null || data.getData() == null) return;
        Uri uri = data.getData();
        try {
            if (requestCode == 71) {
                String json = read(uri);
                JSONObject object = new JSONObject(json);
                if (object.optInt("version", -1) != 8) {
                    toast("Unsupported layout: expected JSON version 8");
                    return;
                }
                getSharedPreferences(PREFS, MODE_PRIVATE).edit().putString(JSON_KEY, json).apply();
                toast("Pojav JSON v8 imported");
            } else if (requestCode == 72) {
                String json = getSharedPreferences(PREFS, MODE_PRIVATE).getString(JSON_KEY, DEFAULT_JSON);
                OutputStream out = getContentResolver().openOutputStream(uri);
                if (out == null) throw new IllegalStateException("Cannot open output");
                out.write(json.getBytes(StandardCharsets.UTF_8));
                out.close();
                toast("JSON exported");
            }
        } catch (Exception e) {
            toast("File error: " + e.getMessage());
        }
    }

    private String read(Uri uri) throws Exception {
        InputStream in = getContentResolver().openInputStream(uri);
        if (in == null) throw new IllegalStateException("Cannot open input");
        java.io.ByteArrayOutputStream out = new java.io.ByteArrayOutputStream();
        byte[] buffer = new byte[4096]; int count;
        while ((count = in.read(buffer)) != -1) out.write(buffer, 0, count);
        in.close();
        return new String(out.toByteArray(), StandardCharsets.UTF_8);
    }

    private void section(String label) {
        TextView t = text(label, 12, 0xFF70B7FF);
        t.setTypeface(null, 1);
        LinearLayout.LayoutParams p = params(-1, -2); p.topMargin = dp(28); p.bottomMargin = dp(10);
        root.addView(t, p);
    }
    private void addButton(String label, View.OnClickListener click) {
        Button b = new Button(this); b.setText(label); b.setAllCaps(false);
        b.setTextColor(0xFFFFFFFF);
        b.setBackgroundTintList(android.content.res.ColorStateList.valueOf(0xFF263449));
        b.setOnClickListener(click);
        LinearLayout.LayoutParams p = params(-1, dp(54)); p.bottomMargin = dp(9);
        root.addView(b, p);
    }
    private TextView text(String value, int size, int color) {
        TextView t = new TextView(this); t.setText(value); t.setTextSize(size); t.setTextColor(color); return t;
    }
    private LinearLayout.LayoutParams params(int w, int h) { return new LinearLayout.LayoutParams(w, h); }
    private int dp(float v) { return (int)(v * getResources().getDisplayMetrics().density + 0.5f); }
    private void toast(String s) { Toast.makeText(this, s, Toast.LENGTH_SHORT).show(); }
}
