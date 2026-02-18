package com.helixforge;

import android.os.Bundle;
import android.widget.TextView;
import android.widget.ScrollView;
import android.widget.LinearLayout;
import androidx.appcompat.app.AppCompatActivity;

public class MainActivity extends AppCompatActivity {
    static {
        System.loadLibrary("helixforge");
    }
    private native String initHelixForge();

    @Override
    protected void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);

        LinearLayout layout = new LinearLayout(this);
        layout.setOrientation(LinearLayout.VERTICAL);
        layout.setPadding(32, 32, 32, 32);

        TextView title = new TextView(this);
        title.setText("HelixForge v2 — Snapdragon Pure Translator");
        title.setTextSize(22);
        title.setTextColor(0xFF00FF00); // strong green for real hardware
        layout.addView(title);

        ScrollView scroll = new ScrollView(this);
        TextView status = new TextView(this);
        status.setTextSize(16);
        status.setTextColor(0xFFFFFFFF);
        scroll.addView(status);
        layout.addView(scroll);

        setContentView(layout);

        // Live status from native core
        String fullStatus = initHelixForge();
        status.setText(fullStatus);
    }
}
