package com.vision.interciclo;

import android.graphics.Color;
import android.os.Build;
import android.os.Bundle;
import android.util.Log;
import android.view.Gravity;
import android.view.View;
import android.view.ViewGroup;
import android.view.WindowInsets;
import android.view.WindowInsetsController;
import android.view.WindowManager;
import android.widget.AdapterView;
import android.widget.ArrayAdapter;
import android.widget.Button;
import android.widget.FrameLayout;
import android.widget.LinearLayout;
import android.widget.SeekBar;
import android.widget.Spinner;
import android.widget.TextView;
import android.widget.Toast;
import org.opencv.android.CameraActivity;
import org.opencv.android.CameraBridgeViewBase;
import org.opencv.android.JavaCameraView;
import org.opencv.android.OpenCVLoader;
import org.opencv.core.Mat;
import java.util.Collections;
import java.util.List;
import java.util.Locale;

// #Generado con IA: actividad principal Android con camara, sliders y pasos intermedios
public class MainActivity extends CameraActivity
        implements CameraBridgeViewBase.CvCameraViewListener2 {

    private static final String TAG = "VisionInterciclo";
    private static final String[] NOMBRES_VISTA = {
        "Original + térmico", "Original", "Gris", "Ecualización",
        "Gaussiano", "Sobel", "Morfología", "Térmico"
    };

    private JavaCameraView camera;
    private TextView txtMetricas;
    private LinearLayout panelControles;

    private volatile int kGauss = 5;
    private volatile int kMorf = 3;
    private volatile int umbralBorde = 70;
    private volatile int nivelRealce = 4;
    private volatile int vista = 0;
    private volatile boolean usarOpenCL = false;
    private boolean openCLDisponible = false;
    private String nombreGPU = "CPU";
    private int contadorFrames = 0;

    private static native boolean nativeTieneOpenCL();
    private static native String nativeNombreGPU();
    private static native boolean nativeProcesar(
            long rgbaAddr, int kGauss, int kMorf, int umbralBorde,
            int nivelRealce, int vista, boolean usarOpenCL, double[] metricas);

    @Override
    public void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);
        getWindow().addFlags(WindowManager.LayoutParams.FLAG_KEEP_SCREEN_ON);

        try {
            if (!OpenCVLoader.initLocal()) {
                throw new IllegalStateException("No se pudo cargar OpenCV");
            }
            System.loadLibrary("vision_android");
            openCLDisponible = nativeTieneOpenCL();
            if (openCLDisponible) {
                nombreGPU = nativeNombreGPU();
            }

            FrameLayout raiz = new FrameLayout(this);
            if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.R) {
                getWindow().setDecorFitsSystemWindows(false);
                raiz.setOnApplyWindowInsetsListener((view, insets) -> {
                    // Mantiene los controles fuera del recorte de la cámara y de las barras.
                    android.graphics.Insets zonaSegura = insets.getInsets(
                            WindowInsets.Type.systemBars() | WindowInsets.Type.displayCutout());
                    view.setPadding(zonaSegura.left, zonaSegura.top,
                            zonaSegura.right, zonaSegura.bottom);
                    return insets;
                });
            }

            camera = new JavaCameraView(this, 0);
            camera.setMaxFrameSize(640, 480);
            camera.setCvCameraViewListener(this);
            raiz.addView(camera, new FrameLayout.LayoutParams(
                    ViewGroup.LayoutParams.MATCH_PARENT,
                    ViewGroup.LayoutParams.MATCH_PARENT));

            construirInterfaz(raiz);
            setContentView(raiz);
        } catch (RuntimeException | UnsatisfiedLinkError e) {
            Log.e(TAG, "Error de inicializacion", e);
            TextView error = new TextView(this);
            error.setText("Error: " + e.getMessage());
            error.setTextColor(Color.WHITE);
            error.setTextSize(18);
            setContentView(error);
        }
    }

    private void construirInterfaz(FrameLayout raiz) {
        LinearLayout barraSuperior = new LinearLayout(this);
        barraSuperior.setOrientation(LinearLayout.HORIZONTAL);
        barraSuperior.setBackgroundColor(Color.argb(170, 0, 0, 0));
        barraSuperior.setPadding(16, 10, 16, 10);
        barraSuperior.setGravity(Gravity.CENTER_VERTICAL);

        txtMetricas = new TextView(this);
        txtMetricas.setTextColor(Color.GREEN);
        txtMetricas.setTextSize(13);
        txtMetricas.setText("Iniciando camara...");
        LinearLayout.LayoutParams lpTexto = new LinearLayout.LayoutParams(
                0, ViewGroup.LayoutParams.WRAP_CONTENT, 1f);
        barraSuperior.addView(txtMetricas, lpTexto);

        Spinner listaVistas = new Spinner(this, Spinner.MODE_DROPDOWN);
        ArrayAdapter<String> opciones = new ArrayAdapter<>(this,
                android.R.layout.simple_spinner_item, NOMBRES_VISTA);
        opciones.setDropDownViewResource(android.R.layout.simple_spinner_dropdown_item);
        listaVistas.setAdapter(opciones);
        listaVistas.setContentDescription("Vista del filtro");
        listaVistas.setSelection(vista);
        listaVistas.setOnItemSelectedListener(new AdapterView.OnItemSelectedListener() {
            @Override
            public void onItemSelected(AdapterView<?> padre, View item, int posicion, long id) {
                vista = posicion;
            }

            @Override
            public void onNothingSelected(AdapterView<?> padre) {}
        });
        barraSuperior.addView(listaVistas);

        Button btnModo = new Button(this);
        btnModo.setText(openCLDisponible ? "CPU" : "Solo CPU");
        btnModo.setTextSize(11);
        btnModo.setOnClickListener(v -> {
            if (!openCLDisponible) {
                Toast.makeText(this, "OpenCL GPU no disponible en este SDK/dispositivo",
                        Toast.LENGTH_SHORT).show();
                return;
            }
            usarOpenCL = !usarOpenCL;
            btnModo.setText(usarOpenCL ? "OpenCL" : "CPU");
        });
        barraSuperior.addView(btnModo);

        Button btnOcultar = new Button(this);
        btnOcultar.setText("Controles");
        btnOcultar.setTextSize(11);
        btnOcultar.setOnClickListener(v -> {
            boolean visible = panelControles.getVisibility() == View.VISIBLE;
            panelControles.setVisibility(visible ? View.GONE : View.VISIBLE);
        });
        barraSuperior.addView(btnOcultar);

        raiz.addView(barraSuperior, new FrameLayout.LayoutParams(
                ViewGroup.LayoutParams.MATCH_PARENT,
                ViewGroup.LayoutParams.WRAP_CONTENT, Gravity.TOP));

        panelControles = new LinearLayout(this);
        panelControles.setOrientation(LinearLayout.VERTICAL);
        panelControles.setBackgroundColor(Color.argb(170, 0, 0, 0));
        panelControles.setPadding(20, 10, 20, 12);

        agregarSlider(panelControles, "Gauss", 75, kGauss, val -> kGauss = val);
        agregarSlider(panelControles, "Morf", 21, kMorf, val -> kMorf = val);
        agregarSlider(panelControles, "Umbral", 255, umbralBorde, val -> umbralBorde = val);
        agregarSlider(panelControles, "Realce", 32, nivelRealce, val -> nivelRealce = val);

        raiz.addView(panelControles, new FrameLayout.LayoutParams(
                ViewGroup.LayoutParams.MATCH_PARENT,
                ViewGroup.LayoutParams.WRAP_CONTENT, Gravity.BOTTOM));
    }

    private interface CambioSlider {
        void alCambiar(int valor);
    }

    private void agregarSlider(LinearLayout padre, String nombre, int max,
                               int inicial, CambioSlider listener) {
        LinearLayout fila = new LinearLayout(this);
        fila.setOrientation(LinearLayout.HORIZONTAL);
        fila.setGravity(Gravity.CENTER_VERTICAL);

        TextView etiqueta = new TextView(this);
        etiqueta.setTextColor(Color.WHITE);
        etiqueta.setTextSize(12);
        etiqueta.setText(nombre + ": " + inicial);
        etiqueta.setMinWidth(180);
        fila.addView(etiqueta);

        SeekBar seek = new SeekBar(this);
        seek.setMax(max);
        seek.setProgress(inicial);
        seek.setOnSeekBarChangeListener(new SeekBar.OnSeekBarChangeListener() {
            @Override public void onProgressChanged(SeekBar s, int progress, boolean fromUser) {
                etiqueta.setText(nombre + ": " + progress);
                listener.alCambiar(progress);
            }
            @Override public void onStartTrackingTouch(SeekBar s) {}
            @Override public void onStopTrackingTouch(SeekBar s) {}
        });
        fila.addView(seek, new LinearLayout.LayoutParams(
                0, ViewGroup.LayoutParams.WRAP_CONTENT, 1f));

        padre.addView(fila);
    }

    @Override
    protected List<? extends CameraBridgeViewBase> getCameraViewList() {
        return camera == null ? Collections.emptyList()
                              : Collections.singletonList(camera);
    }

    @Override
    public void onWindowFocusChanged(boolean tieneFoco) {
        super.onWindowFocusChanged(tieneFoco);
        if (!tieneFoco) {
            return;
        }
        if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.R) {
            WindowInsetsController barras = getWindow().getInsetsController();
            if (barras != null) {
                barras.setSystemBarsBehavior(
                        WindowInsetsController.BEHAVIOR_SHOW_TRANSIENT_BARS_BY_SWIPE);
                barras.hide(WindowInsets.Type.systemBars());
            }
        } else {
            getWindow().getDecorView().setSystemUiVisibility(
                    View.SYSTEM_UI_FLAG_FULLSCREEN | View.SYSTEM_UI_FLAG_HIDE_NAVIGATION
                            | View.SYSTEM_UI_FLAG_IMMERSIVE_STICKY);
        }
    }

    @Override public void onResume() {
        super.onResume();
        if (camera != null) camera.enableView();
    }

    @Override public void onPause() {
        if (camera != null) camera.disableView();
        super.onPause();
    }

    @Override public void onDestroy() {
        if (camera != null) camera.disableView();
        super.onDestroy();
    }

    @Override public void onCameraViewStarted(int width, int height) {
        Log.i(TAG, "Camara iniciada: " + width + "x" + height);
    }

    @Override public void onCameraViewStopped() {}

    @Override
    public Mat onCameraFrame(CameraBridgeViewBase.CvCameraViewFrame frame) {
        Mat rgba = frame.rgba();
        double[] metricas = new double[3];
        boolean ok = nativeProcesar(rgba.getNativeObjAddr(), kGauss, kMorf,
                umbralBorde, nivelRealce, vista, usarOpenCL, metricas);

        contadorFrames++;
        if (ok && (contadorFrames % 8 == 0)) {
            String modo = usarOpenCL ? ("OpenCL (" + nombreGPU + ")") : "CPU";
            String texto = String.format(Locale.US,
                    "%s | %.1f ms | %.1f FPS | RAM: %.1f MB",
                    modo, metricas[0], metricas[1], metricas[2]);
            runOnUiThread(() -> txtMetricas.setText(texto));
        }
        return rgba;
    }
}
