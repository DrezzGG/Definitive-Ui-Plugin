package com.drezz.pojavcontrol;

import android.app.Activity;
import android.content.Intent;
import android.content.pm.ResolveInfo;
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
import org.json.JSONArray;
import org.json.JSONObject;
import java.io.InputStream;
import java.io.OutputStream;
import java.nio.charset.StandardCharsets;
import java.util.List;

public class MainActivity extends Activity {
    private LinearLayout root, keyList;
    private static final String PREFS="layout_store", JSON_KEY="layout_v8";
    private static final String DEFAULT_JSON="{\"version\":8,\"scaledAt\":100.0,\"mControlDataList\":[],\"mDrawerDataList\":[],\"mJoystickDataList\":[]}";
    private JSONObject layout;

    @Override protected void onCreate(Bundle state) {
        super.onCreate(state);
        try { layout=new JSONObject(getSharedPreferences(PREFS,MODE_PRIVATE).getString(JSON_KEY,DEFAULT_JSON)); }
        catch(Exception e) { layout=parseDefault(); }
        buildUi();
    }
    private JSONObject parseDefault(){try{return new JSONObject(DEFAULT_JSON);}catch(Exception e){return new JSONObject();}}

    private void buildUi() {
        ScrollView scroll=new ScrollView(this);
        root=new LinearLayout(this); root.setOrientation(LinearLayout.VERTICAL);
        root.setPadding(dp(20),dp(26),dp(20),dp(28)); root.setBackgroundColor(0xFF10141D);
        scroll.addView(root); setContentView(scroll);

        TextView title=text("POJAV CONTROL",27,0xFFFFFFFF); title.setTypeface(null,1); root.addView(title);
        root.addView(text("Launcher  •  Virtual mouse  •  Pojav layout editor",13,0xFF9EADBF));

        section("CONTROL CENTER");
        addButton("Overlay permission",v->{
            if(!Settings.canDrawOverlays(this)) startActivity(new Intent(Settings.ACTION_MANAGE_OVERLAY_PERMISSION,Uri.parse("package:"+getPackageName())));
            else toast("Overlay permission active");
        });
        addButton("Accessibility gesture service",v->startActivity(new Intent(Settings.ACTION_ACCESSIBILITY_SETTINGS)));
        addButton("Start virtual mouse overlay",v->{
            if(!Settings.canDrawOverlays(this)){toast("Enable overlay permission first");startActivity(new Intent(Settings.ACTION_MANAGE_OVERLAY_PERMISSION,Uri.parse("package:"+getPackageName())));return;}
            startForegroundService(new Intent(this,OverlayService.class)); toast("Virtual mouse started");
        });
        addButton("Stop overlay",v->stopService(new Intent(this,OverlayService.class)));

        section("POJAV JSON V8 EDITOR");
        keyList=new LinearLayout(this); keyList.setOrientation(LinearLayout.VERTICAL); root.addView(keyList);
        refreshKeys();
        addButton("＋ Add WASD + SPACE preset",v->addPreset());
        addButton("Import Pojav JSON v8",v->{
            Intent i=new Intent(Intent.ACTION_OPEN_DOCUMENT);i.setType("application/json");i.addCategory(Intent.CATEGORY_OPENABLE);startActivityForResult(i,71);
        });
        addButton("Export Pojav JSON v8",v->{
            Intent i=new Intent(Intent.ACTION_CREATE_DOCUMENT);i.setType("application/json");i.putExtra(Intent.EXTRA_TITLE,"pojav-control-layout.json");startActivityForResult(i,72);
        });

        section("APP LAUNCHER");
        addButton("Show installed apps",v->showApps());
        TextView note=text("Important: Pojav JSON keycodes are intended for Pojav's own control engine. Android blocks ordinary apps from injecting hardware keyboard events into unrelated games. The overlay mouse uses Accessibility touch gestures, not a true HID mouse.",12,0xFFFFC66D);
        LinearLayout.LayoutParams np=params(-1,-2);np.topMargin=dp(18);root.addView(note,np);
        root.addView(text("v0.2.0 • Android 8.0+ • ARM32/ARM64",12,0xFF8292A7));
    }

    private void refreshKeys(){
        keyList.removeAllViews();
        JSONArray a=layout.optJSONArray("mControlDataList"); if(a==null){a=new JSONArray();try{layout.put("mControlDataList",a);}catch(Exception ignored){}}
        if(a.length()==0){keyList.addView(text("No controls yet. Add the WASD preset or import a Pojav layout.",12,0xFF9EADBF));return;}
        for(int i=0;i<a.length();i++){
            JSONObject item=a.optJSONObject(i); if(item==null)continue;
            final int index=i;
            LinearLayout row=new LinearLayout(this);row.setGravity(Gravity.CENTER_VERTICAL);
            TextView label=text(item.optString("name","Control")+"  •  key "+firstKey(item),14,0xFFFFFFFF);
            row.addView(label,new LinearLayout.LayoutParams(0,dp(44),1));
            Button remove=new Button(this);remove.setText("Remove");remove.setAllCaps(false);
            remove.setOnClickListener(v->{removeControl(index);});
            row.addView(remove);keyList.addView(row);
        }
    }
    private String firstKey(JSONObject o){JSONArray k=o.optJSONArray("keycodes");return k==null||k.length()==0?"?":String.valueOf(k.optInt(0,-1));}
    private void addPreset(){
        JSONArray a=layout.optJSONArray("mControlDataList");
        try{
            if(a==null){a=new JSONArray();layout.put("mControlDataList",a);}
            addKey(a,"W",87,"${margin} * 2 + ${width}","${bottom} - ${margin} * 3 - ${height} * 2");
            addKey(a,"A",65,"${margin} * 2","${bottom} - ${margin} * 2 - ${height}");
            addKey(a,"S",83,"${margin} * 2 + ${width}","${bottom} - ${margin} * 2 - ${height}");
            addKey(a,"D",68,"${margin} * 4 + ${width} * 2","${bottom} - ${margin} * 2 - ${height}");
            addKey(a,"SPACE",32,"${right} - ${margin} * 2 - ${width}","${bottom} - ${margin} * 2 - ${height}");
            addKey(a,"SHIFT",340,"${right} - ${margin} * 4 - ${width} * 2","${bottom} - ${margin} * 2 - ${height}");
            saveLayout();refreshKeys();toast("WASD preset added");
        }catch(Exception e){toast("Could not add preset: "+e.getMessage());}
    }
    private void addKey(JSONArray a,String name,int code,String x,String y)throws Exception{
        JSONObject o=new JSONObject();o.put("name",name);o.put("dynamicX",x);o.put("dynamicY",y);
        JSONArray keys=new JSONArray();keys.put(code);keys.put(-1);keys.put(-1);keys.put(-1);o.put("keycodes",keys);
        o.put("opacity",0.72);o.put("bgColor",1291845632);o.put("strokeColor",-1);o.put("strokeWidth",0.0);o.put("cornerRadius",8.0);
        o.put("isToggle",false);o.put("displayInGame",true);o.put("displayInMenu",false);o.put("isSwipeable",false);o.put("passThruEnabled",false);
        o.put("width",52.0);o.put("height",52.0);a.put(o);
    }
    private void removeControl(int index){
        JSONArray old=layout.optJSONArray("mControlDataList");if(old==null)return;
        JSONArray next=new JSONArray();for(int i=0;i<old.length();i++)if(i!=index)next.put(old.opt(i));
        try{layout.put("mControlDataList",next);saveLayout();refreshKeys();}catch(Exception e){toast("Remove failed");}
    }
    private void saveLayout(){getSharedPreferences(PREFS,MODE_PRIVATE).edit().putString(JSON_KEY,layout.toString()).apply();}
    private void showApps(){
        Intent query=new Intent(Intent.ACTION_MAIN,null);query.addCategory(Intent.CATEGORY_LAUNCHER);
        List<ResolveInfo> apps=getPackageManager().queryIntentActivities(query,0);
        java.util.Collections.sort(apps,(a,b)->String.valueOf(a.loadLabel(getPackageManager())).compareToIgnoreCase(String.valueOf(b.loadLabel(getPackageManager()))));
        section("INSTALLED APPS");
        for(ResolveInfo app:apps){
            final String pkg=app.activityInfo.packageName;
            addButton(String.valueOf(app.loadLabel(getPackageManager())),v->{
                Intent launch=getPackageManager().getLaunchIntentForPackage(pkg);
                if(launch!=null)startActivity(launch);else toast("App cannot be launched");
            });
        }
    }
    @Override protected void onActivityResult(int request,int result,Intent data){
        super.onActivityResult(request,result,data);if(result!=RESULT_OK||data==null||data.getData()==null)return;
        try{
            if(request==71){
                String raw=read(data.getData());JSONObject parsed=new JSONObject(raw);
                if(parsed.optInt("version",-1)!=8||parsed.optJSONArray("mControlDataList")==null)throw new Exception("Not a valid Pojav JSON v8 layout");
                layout=parsed;saveLayout();refreshKeys();toast("Layout imported");
            }else if(request==72){
                OutputStream out=getContentResolver().openOutputStream(data.getData());
                if(out==null)throw new Exception("Cannot open file");out.write((layout.toString(2)+"\n").getBytes(StandardCharsets.UTF_8));out.close();toast("Layout exported");
            }
        }catch(Exception e){toast("JSON error: "+e.getMessage());}
    }
    private String read(Uri u)throws Exception{
        InputStream in=getContentResolver().openInputStream(u);if(in==null)throw new Exception("Cannot read file");
        java.io.ByteArrayOutputStream b=new java.io.ByteArrayOutputStream();byte[] buf=new byte[4096];int n;while((n=in.read(buf))!=-1)b.write(buf,0,n);in.close();return new String(b.toByteArray(),StandardCharsets.UTF_8);
    }
    private void section(String s){TextView t=text(s,12,0xFF70B7FF);t.setTypeface(null,1);LinearLayout.LayoutParams p=params(-1,-2);p.topMargin=dp(25);p.bottomMargin=dp(8);root.addView(t,p);}
    private void addButton(String s,View.OnClickListener l){Button b=new Button(this);b.setText(s);b.setAllCaps(false);b.setTextColor(-1);b.setBackgroundTintList(android.content.res.ColorStateList.valueOf(0xFF263449));b.setOnClickListener(l);LinearLayout.LayoutParams p=params(-1,dp(52));p.bottomMargin=dp(8);root.addView(b,p);}
    private TextView text(String s,int z,int c){TextView t=new TextView(this);t.setText(s);t.setTextSize(z);t.setTextColor(c);return t;}
    private LinearLayout.LayoutParams params(int w,int h){return new LinearLayout.LayoutParams(w,h);}
    private int dp(float x){return (int)(x*getResources().getDisplayMetrics().density+0.5f);}
    private void toast(String s){Toast.makeText(this,s,Toast.LENGTH_SHORT).show();}
}
