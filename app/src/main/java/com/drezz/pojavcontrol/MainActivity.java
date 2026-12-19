package com.drezz.pojavcontrol;

import android.app.Activity;
import android.content.Intent;
import android.net.Uri;
import android.os.Bundle;
import android.provider.Settings;
import android.view.Gravity;
import android.view.View;
import android.widget.Button;
import android.widget.LinearLayout;
import android.widget.ScrollView;
import android.widget.TextView;
import android.widget.Toast;

public class MainActivity extends Activity {
    private LinearLayout root;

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
        TextView subtitle = text("Virtual mouse • keyboard overlay • Pojav JSON v8", 13, 0xFF9EADBF);
        LinearLayout.LayoutParams sub = params(-1, -2); sub.topMargin = dp(7); root.addView(subtitle, sub);

        section("CONTROL CENTER");
        addButton("Enable overlay permission", v -> {
            if (!Settings.canDrawOverlays(this)) {
                Intent i = new Intent(Settings.ACTION_MANAGE_OVERLAY_PERMISSION, Uri.parse("package:" + getPackageName()));
                startActivity(i);
            } else toast("Overlay permission already enabled");
        });
        addButton("Enable accessibility input", v -> startActivity(new Intent(Settings.ACTION_ACCESSIBILITY_SETTINGS)));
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

        section("LAYOUT");
        addButton("Import Pojav JSON v8", v -> {
            Intent i = new Intent(Intent.ACTION_OPEN_DOCUMENT);
            i.setType("application/json");
            i.addCategory(Intent.CATEGORY_OPENABLE);
            startActivityForResult(i, 71);
        });
        addButton("Export default JSON", v -> {
            Intent i = new Intent(Intent.ACTION_CREATE_DOCUMENT);
            i.setType("application/json");
            i.putExtra(Intent.EXTRA_TITLE, "pojav-control-layout.json");
            startActivityForResult(i, 72);
        });
        TextView note = text("Android limits: accessibility gestures can tap and swipe, but they do not create real hardware keyboard events in every game. Pojav JSON keycodes are retained for compatibility work; full game-key injection needs a supported integration.", 12, 0xFFFFC66D);
        LinearLayout.LayoutParams n = params(-1, -2); n.topMargin = dp(18); root.addView(note, n);

        section("APP INFO");
        TextView info = text("Version 0.1.0 • Android 8.0+ • 32-bit / 64-bit", 12, 0xFF9EADBF);
        root.addView(info);
    }

    private void section(String label) {
        TextView t = text(label, 12, 0xFF70B7FF);
        t.setTypeface(null, 1);
        LinearLayout.LayoutParams p = params(-1, -2); p.topMargin = dp(28); p.bottomMargin = dp(10);
        root.addView(t, p);
    }

    private void addButton(String label, View.OnClickListener click) {
        Button b = new Button(this);
        b.setText(label);
        b.setAllCaps(false);
        b.setTextColor(0xFFFFFFFF);
        b.setBackgroundTintList(android.content.res.ColorStateList.valueOf(0xFF263449));
        b.setOnClickListener(click);
        LinearLayout.LayoutParams p = params(-1, dp(54)); p.bottomMargin = dp(9);
        root.addView(b, p);
    }

    private TextView text(String value, int size, int color) {
        TextView t = new TextView(this);
        t.setText(value); t.setTextSize(size); t.setTextColor(color);
        return t;
    }
    private LinearLayout.LayoutParams params(int w, int h) { return new LinearLayout.LayoutParams(w, h); }
    private int dp(float v) { return (int)(v * getResources().getDisplayMetrics().density + 0.5f); }
    private void toast(String s) { Toast.makeText(this, s, Toast.LENGTH_SHORT).show(); }
}
