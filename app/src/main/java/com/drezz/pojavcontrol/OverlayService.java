package com.drezz.pojavcontrol;

import android.app.Notification;
import android.app.NotificationChannel;
import android.app.NotificationManager;
import android.app.Service;
import android.content.Context;
import android.content.Intent;
import android.graphics.Color;
import android.graphics.PixelFormat;
import android.graphics.drawable.GradientDrawable;
import android.os.Build;
import android.os.IBinder;
import android.view.Gravity;
import android.view.MotionEvent;
import android.view.View;
import android.view.WindowManager;
import android.widget.LinearLayout;
import android.widget.TextView;

public class OverlayService extends Service {
    private WindowManager windowManager;
    private View panel;

    @Override public void onCreate() {
        super.onCreate();
        startForeground(41, makeNotification());
        if (Build.VERSION.SDK_INT >= 26) {
            windowManager = (WindowManager)getSystemService(WINDOW_SERVICE);
            showPanel();
        }
    }

    private Notification makeNotification() {
        String channel = "pojav_control_overlay";
        if (Build.VERSION.SDK_INT >= 26) {
            NotificationChannel c = new NotificationChannel(channel, "Pojav Control", NotificationManager.IMPORTANCE_LOW);
            ((NotificationManager)getSystemService(NOTIFICATION_SERVICE)).createNotificationChannel(c);
        }
        if (Build.VERSION.SDK_INT >= 26) return new Notification.Builder(this, channel)
            .setContentTitle("Pojav Control active").setContentText("Floating touch controls are running")
            .setSmallIcon(android.R.drawable.ic_media_play).build();
        return new Notification.Builder(this).setContentTitle("Pojav Control active")
            .setSmallIcon(android.R.drawable.ic_media_play).build();
    }

    private void showPanel() {
        LinearLayout box = new LinearLayout(this);
        box.setOrientation(LinearLayout.VERTICAL);
        box.setPadding(dp(8), dp(8), dp(8), dp(8));
        GradientDrawable bg = new GradientDrawable();
        bg.setColor(0xDD172334); bg.setCornerRadius(dp(16)); bg.setStroke(dp(1), 0xFF5B8FC7);
        box.setBackground(bg);

        TextView header = label("POJAV  ⋮", 13);
        box.addView(header);
        header.setOnTouchListener(new View.OnTouchListener() {
            float sx, sy; int ox, oy;
            @Override public boolean onTouch(View v, MotionEvent e) {
                WindowManager.LayoutParams lp = (WindowManager.LayoutParams)panel.getLayoutParams();
                if (e.getAction() == MotionEvent.ACTION_DOWN) { sx=e.getRawX(); sy=e.getRawY(); ox=lp.x; oy=lp.y; return true; }
                if (e.getAction() == MotionEvent.ACTION_MOVE) { lp.x=ox+(int)(e.getRawX()-sx); lp.y=oy+(int)(e.getRawY()-sy); windowManager.updateViewLayout(panel,lp); return true; }
                return true;
            }
        });

        LinearLayout row = new LinearLayout(this);
        row.setOrientation(LinearLayout.HORIZONTAL);
        row.addView(control("◀", -1)); row.addView(control("▲", -1)); row.addView(control("▼", -1)); row.addView(control("▶", -1));
        box.addView(row);
        LinearLayout row2 = new LinearLayout(this);
        row2.setOrientation(LinearLayout.HORIZONTAL);
        row2.addView(control("TAP", 0)); row2.addView(control("SWIPE", 1)); row2.addView(control("HIDE", 2));
        box.addView(row2);

        panel = box;
        WindowManager.LayoutParams lp = new WindowManager.LayoutParams(
            WindowManager.LayoutParams.WRAP_CONTENT, WindowManager.LayoutParams.WRAP_CONTENT,
            WindowManager.LayoutParams.TYPE_APPLICATION_OVERLAY,
            WindowManager.LayoutParams.FLAG_NOT_FOCUSABLE | WindowManager.LayoutParams.FLAG_LAYOUT_IN_SCREEN,
            PixelFormat.TRANSLUCENT);
        lp.gravity = Gravity.TOP | Gravity.RIGHT; lp.x = dp(12); lp.y = dp(100);
        windowManager.addView(panel, lp);
    }

    private View control(String name, int action) {
        TextView t = label(name, 12);
        t.setGravity(Gravity.CENTER);
        t.setPadding(dp(10), dp(9), dp(10), dp(9));
        t.setBackgroundColor(0xFF30445E);
        LinearLayout.LayoutParams p = new LinearLayout.LayoutParams(0, dp(42), 1);
        p.setMargins(dp(2), dp(3), dp(2), dp(3));
        t.setLayoutParams(p);
        t.setOnClickListener(v -> {
            int[] pos = new int[2]; t.getLocationOnScreen(pos);
            float x = pos[0] + t.getWidth()/2f, y = pos[1] + t.getHeight()/2f;
            if (action == 0) ControlAccessibilityService.tap(x, y);
            else if (action == 1) ControlAccessibilityService.swipe(x, y, x + dp(90), y, 250);
            else if (action == 2) stopSelf();
            else ControlAccessibilityService.tap(x, y);
        });
        return t;
    }

    private TextView label(String s, int size) {
        TextView t = new TextView(this); t.setText(s); t.setTextColor(Color.WHITE); t.setTextSize(size); return t;
    }
    private int dp(float v) { return (int)(v*getResources().getDisplayMetrics().density+0.5f); }
    @Override public int onStartCommand(Intent intent, int flags, int startId) { return START_STICKY; }
    @Override public void onDestroy() { if (panel != null && windowManager != null) windowManager.removeView(panel); super.onDestroy(); }
    @Override public IBinder onBind(Intent intent) { return null; }
}
