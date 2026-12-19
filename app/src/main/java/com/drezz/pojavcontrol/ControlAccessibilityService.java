package com.drezz.pojavcontrol;

import android.accessibilityservice.AccessibilityService;
import android.accessibilityservice.GestureDescription;
import android.graphics.Path;
import android.os.Build;
import android.view.accessibility.AccessibilityEvent;

public class ControlAccessibilityService extends AccessibilityService {
    private static ControlAccessibilityService instance;
    @Override public void onServiceConnected(){super.onServiceConnected();instance=this;}
    @Override public void onAccessibilityEvent(AccessibilityEvent event){}
    @Override public void onInterrupt(){}
    @Override public void onDestroy(){if(instance==this)instance=null;super.onDestroy();}
    public static boolean isConnected(){return instance!=null;}
    public static boolean tap(float x,float y){
        if(instance==null||Build.VERSION.SDK_INT<24)return false;
        Path p=new Path();p.moveTo(x,y);
        return instance.dispatchGesture(new GestureDescription.Builder().addStroke(new GestureDescription.StrokeDescription(p,0,65)).build(),null,null);
    }
    public static boolean doubleTap(float x,float y){
        if(instance==null||Build.VERSION.SDK_INT<24)return false;
        Path p1=new Path();p1.moveTo(x,y);Path p2=new Path();p2.moveTo(x,y);
        GestureDescription.Builder b=new GestureDescription.Builder();
        b.addStroke(new GestureDescription.StrokeDescription(p1,0,55));
        b.addStroke(new GestureDescription.StrokeDescription(p2,135,55));
        return instance.dispatchGesture(b.build(),null,null);
    }
    public static boolean swipe(float x1,float y1,float x2,float y2,long duration){
        if(instance==null||Build.VERSION.SDK_INT<24)return false;
        Path p=new Path();p.moveTo(x1,y1);p.lineTo(x2,y2);
        return instance.dispatchGesture(new GestureDescription.Builder().addStroke(new GestureDescription.StrokeDescription(p,0,Math.max(40,duration))).build(),null,null);
    }
}
