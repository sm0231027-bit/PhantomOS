package com.example.phantomos;

import android.app.Activity;
import android.graphics.Color;
import android.graphics.Insets;
import android.graphics.Typeface;
import android.os.Build;
import android.os.Bundle;
import android.os.Handler;
import android.os.Looper;
import android.view.Gravity;
import android.view.WindowInsets;
import android.view.inputmethod.EditorInfo;
import android.widget.EditText;
import android.widget.LinearLayout;
import android.widget.ScrollView;
import android.widget.TextView;

public class MainActivity extends Activity {
    static { System.loadLibrary("phantomos"); }

    private native String runCommand(String line);

    private final Handler handler = new Handler(Looper.getMainLooper());

    @Override
    protected void onCreate(Bundle state) {
        super.onCreate(state);
        showSplash();
    }

    private void showSplash() {
        TextView logo = text("PHANTOM OS\n\nЗагрузка...", 32);
        logo.setTextColor(Color.MAGENTA);
        logo.setGravity(Gravity.CENTER);
        logo.setBackgroundColor(Color.BLACK);
        logo.setAlpha(0f);
        setContentView(logo);
        logo.animate().alpha(1f).setDuration(1500);
        handler.postDelayed(this::showTerminal, 2500);
    }

    private void showTerminal() {
        TextView output = text("Phantom OS 1.0. Напишите help\n", 16);
        ScrollView scroll = new ScrollView(this);
        scroll.addView(output);

        EditText input = new EditText(this);
        input.setTextColor(Color.WHITE);
        input.setHintTextColor(Color.GRAY);
        input.setHint("phantom>");
        input.setSingleLine();
        input.setImeOptions(EditorInfo.IME_ACTION_DONE);

        LinearLayout root = new LinearLayout(this);
        root.setOrientation(LinearLayout.VERTICAL);
        root.setBackgroundColor(Color.BLACK);
        root.addView(scroll, new LinearLayout.LayoutParams(-1, 0, 1));
        root.addView(input, new LinearLayout.LayoutParams(-1, -2));

        if (Build.VERSION.SDK_INT >= 30) {
            root.setOnApplyWindowInsetsListener((v, insets) -> {
                Insets i = insets.getInsets(
                        WindowInsets.Type.systemBars() | WindowInsets.Type.ime());
                v.setPadding(i.left, i.top, i.right, i.bottom);
                return insets;
            });
        }

        input.setOnEditorActionListener((v, action, event) -> {
            String line = input.getText().toString().trim();
            input.setText("");
            if (line.equals("clear")) output.setText("");
            else if (line.equals("reboot")) showSplash();
            else if (line.equals("exit")) finish();
            else output.append("phantom> " + line + "\n" + runCommand(line));
            scroll.post(() -> scroll.fullScroll(ScrollView.FOCUS_DOWN));
            return true;
        });

        setContentView(root);
    }

    private TextView text(String value, int size) {
        TextView view = new TextView(this);
        view.setText(value);
        view.setTextSize(size);
        view.setTextColor(Color.GREEN);
        view.setTypeface(Typeface.MONOSPACE);
        return view;
    }

    @Override
    protected void onDestroy() {
        handler.removeCallbacksAndMessages(null);
        super.onDestroy();
    }
}
