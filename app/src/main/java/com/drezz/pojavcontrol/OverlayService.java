package com.drezz.pojavcontrol;

import android.app.Notification;
import android.app.NotificationChannel;
import android.app.NotificationManager;
import android.app.Service;
import android.content.Intent;
import android.graphics.Color;
import android.graphics.PixelFormat;
import android.graphics.drawable.GradientDrawable;
import android.os.Build;
import android.os.IBinder;
import android.util.DisplayMetrics;
import android.view.Gravity;
import android.view.MotionEvent;
import android.view.View;
import android.view.WindowManager;
import android.widget.LinearLayout;
import android.widget.TextView;
import android.widget.Toast;

public class OverlayService extends Service {
    private WindowManager wm; private View panel;
    private float cursorX,cursorY; private boolean cursorReady=false;
    @Override public void onCreate(){super.onCreate();startForeground(41,notification());wm=(WindowManager)getSystemService(WINDOW_SERVICE);show();}
    private Notification notification(){
        String id="pojav_control_overlay";
        if(Build.VERSION.SDK_INT>=26){NotificationChannel c=new NotificationChannel(id,"Pojav Control",NotificationManager.IMPORTANCE_LOW);((NotificationManager)getSystemService(NOTIFICATION_SERVICE)).createNotificationChannel(c);return new Notification.Builder(this,id).setContentTitle("Pojav Control active").setContentText("Virtual mouse overlay running").setSmallIcon(android.R.drawable.ic_media_play).build();}
        return new Notification.Builder(this).setContentTitle("Pojav Control active").setSmallIcon(android.R.drawable.ic_media_play).build();
    }
    private void show(){
        LinearLayout box=new LinearLayout(this);box.setOrientation(LinearLayout.VERTICAL);box.setPadding(dp(8),dp(8),dp(8),dp(8));
        GradientDrawable bg=new GradientDrawable();bg.setColor(0xE8172234);bg.setCornerRadius(dp(15));bg.setStroke(dp(1),0xFF5B8FC7);box.setBackground(bg);
        TextView head=label("POJAV CONTROL  ⋮",13);head.setPadding(dp(5),dp(5),dp(5),dp(8));box.addView(head);
        head.setOnTouchListener(new View.OnTouchListener(){float sx,sy;int ox,oy;
            public boolean onTouch(View v,MotionEvent e){WindowManager.LayoutParams p=(WindowManager.LayoutParams)panel.getLayoutParams();
                if(e.getAction()==0){sx=e.getRawX();sy=e.getRawY();ox=p.x;oy=p.y;return true;}
                if(e.getAction()==2){p.x=ox+(int)(e.getRawX()-sx);p.y=oy+(int)(e.getRawY()-sy);wm.updateViewLayout(panel,p);return true;}return true;}});
        TextView hint=label("Touchpad — drag to swipe screen",10);hint.setGravity(Gravity.CENTER);box.addView(hint);
        View pad=new View(this);GradientDrawable padBg=new GradientDrawable();padBg.setColor(0xFF263B55);padBg.setCornerRadius(dp(10));pad.setBackground(padBg);
        LinearLayout.LayoutParams pp=new LinearLayout.LayoutParams(dp(220),dp(112));pp.setMargins(0,dp(3),0,dp(5));box.addView(pad,pp);
        pad.setOnTouchListener(new View.OnTouchListener(){float lastX,lastY;
            public boolean onTouch(View v,MotionEvent e){
                DisplayMetrics d=metrics();if(!cursorReady){cursorX=d.widthPixels*.5f;cursorY=d.heightPixels*.5f;cursorReady=true;}
                if(e.getAction()==MotionEvent.ACTION_DOWN){lastX=e.getX();lastY=e.getY();return true;}
                if(e.getAction()==MotionEvent.ACTION_MOVE){
                    float dx=(e.getX()-lastX)*1.8f,dy=(e.getY()-lastY)*1.8f;
                    float nx=clamp(cursorX+dx,2,d.widthPixels-2),ny=clamp(cursorY+dy,2,d.heightPixels-2);
                    ControlAccessibilityService.swipe(cursorX,cursorY,nx,ny,70);cursorX=nx;cursorY=ny;lastX=e.getX();lastY=e.getY();return true;
                }return true;}});
        LinearLayout row=new LinearLayout(this);row.setOrientation(LinearLayout.HORIZONTAL);
        row.addView(action("LEFT CLICK",0),weight());row.addView(action("DOUBLE TAP",1),weight());box.addView(row);
        LinearLayout row2=new LinearLayout(this);row2.setOrientation(LinearLayout.HORIZONTAL);
        row2.addView(action("SCROLL ↑",2),weight());row2.addView(action("HIDE",3),weight());box.addView(row2);
        panel=box;WindowManager.LayoutParams p=new WindowManager.LayoutParams(-2,-2,WindowManager.LayoutParams.TYPE_APPLICATION_OVERLAY,WindowManager.LayoutParams.FLAG_NOT_FOCUSABLE|WindowManager.LayoutParams.FLAG_LAYOUT_IN_SCREEN,PixelFormat.TRANSLUCENT);p.gravity=Gravity.TOP|Gravity.RIGHT;p.x=dp(10);p.y=dp(90);wm.addView(panel,p);
    }
    private View action(String s,int a){TextView t=label(s,10);t.setGravity(Gravity.CENTER);t.setPadding(dp(7),dp(10),dp(7),dp(10));t.setBackgroundColor(0xFF30445E);LinearLayout.LayoutParams p=weight();p.setMargins(dp(2),dp(3),dp(2),dp(2));t.setLayoutParams(p);t.setOnClickListener(v->{
        if(a==3){stopSelf();return;}if(!ControlAccessibilityService.isConnected()){Toast.makeText(this,"Enable Pojav Control in Accessibility settings",Toast.LENGTH_SHORT).show();return;}
        DisplayMetrics d=metrics();if(!cursorReady){cursorX=d.widthPixels*.5f;cursorY=d.heightPixels*.5f;cursorReady=true;}
        if(a==0)ControlAccessibilityService.tap(cursorX,cursorY);
        else if(a==1)ControlAccessibilityService.doubleTap(cursorX,cursorY);
        else ControlAccessibilityService.swipe(cursorX,cursorY,cursorX,cursorY-d.heightPixels*.12f,220);
    });return t;}
    private DisplayMetrics metrics(){DisplayMetrics d=new DisplayMetrics();wm.getDefaultDisplay().getRealMetrics(d);return d;}
    private float clamp(float v,float a,float b){return Math.max(a,Math.min(b,v));}
    private LinearLayout.LayoutParams weight(){return new LinearLayout.LayoutParams(0,dp(40),1);}
    private TextView label(String s,int z){TextView t=new TextView(this);t.setText(s);t.setTextColor(Color.WHITE);t.setTextSize(z);return t;}
    private int dp(float x){return (int)(x*getResources().getDisplayMetrics().density+0.5f);}
    @Override public int onStartCommand(Intent i,int f,int id){return START_STICKY;}
    @Override public void onDestroy(){if(panel!=null&&wm!=null)wm.removeView(panel);super.onDestroy();}
    @Override public IBinder onBind(Intent i){return null;}
}
