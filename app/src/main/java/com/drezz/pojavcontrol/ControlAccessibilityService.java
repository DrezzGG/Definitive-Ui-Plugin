package com.drezz.pojavcontrol;
import android.accessibilityservice.AccessibilityService;import android.accessibilityservice.GestureDescription;import android.graphics.Path;import android.os.Build;import android.view.accessibility.AccessibilityEvent;
public class ControlAccessibilityService extends AccessibilityService{
 private static ControlAccessibilityService instance;
 public void onServiceConnected(){super.onServiceConnected();instance=this;}public void onAccessibilityEvent(AccessibilityEvent e){}public void onInterrupt(){}public void onDestroy(){if(instance==this)instance=null;super.onDestroy();}public static boolean isConnected(){return instance!=null;}
 public static boolean tap(float x,float y){return gesture(x,y,x,y,65,0);}
 public static boolean doubleTap(float x,float y){if(instance==null)return false;Path p=new Path();p.moveTo(x,y);GestureDescription.Builder b=new GestureDescription.Builder();b.addStroke(new GestureDescription.StrokeDescription(p,0,55));b.addStroke(new GestureDescription.StrokeDescription(p,140,55));return instance.dispatchGesture(b.build(),null,null);}
 public static boolean longPress(float x,float y){return gesture(x,y,x,y,650,0);}
 public static boolean swipe(float x,float y,float nx,float ny,long duration){return gesture(x,y,nx,ny,duration,0);}
 private static boolean gesture(float x,float y,float nx,float ny,long duration,long start){if(instance==null||Build.VERSION.SDK_INT<24)return false;Path p=new Path();p.moveTo(x,y);p.lineTo(nx,ny);return instance.dispatchGesture(new GestureDescription.Builder().addStroke(new GestureDescription.StrokeDescription(p,start,Math.max(40,duration))).build(),null,null);}
}