#include <gtk/gtk.h>
#include <cairo.h>
#include <math.h>
#include <string.h>
#include "tinyexpr.h"
#include "graph.h"

/*
 * Improved graphing widget:
 * - grid and tick marks
 * - labels and function string drawn on canvas
 * - panning (mouse drag) and zoom (mouse wheel)
 * - robust plotting (skip NaN/Inf points)
 */

static char function_text[256] = "sin(x)";  // default function

/* Interactive state (kept in file-scope for simplicity) */
static double g_scale_x = 40.0; /* pixels per math-unit (x) */
static double g_scale_y = 40.0; /* pixels per math-unit (y) */
static double g_offset_x = 0.0; /* pixels offset of origin from center (x) */
static double g_offset_y = 0.0; /* pixels offset of origin from center (y) */
static gboolean g_dragging = FALSE;
static double g_last_x = 0.0;
static double g_last_y = 0.0;

/* Utility: compute a "nice" tick spacing (in math units) so that ticks are ~target_pixels apart */
static double nice_tick_spacing(double pixels_per_unit, double target_pixels) {
    if (pixels_per_unit <= 0) return 1.0;
    double raw = target_pixels / pixels_per_unit;
    if (raw <= 0) return 1.0;
    double expv = floor(log10(raw));
    double base = pow(10.0, expv);
    double factor = raw / base;
    if (factor >= 5.0) return 5.0 * base;
    if (factor >= 2.0) return 2.0 * base;
    return base;
}

static gboolean on_draw(GtkWidget *widget, cairo_t *cr, gpointer data) {
    int width = gtk_widget_get_allocated_width(widget);
    int height = gtk_widget_get_allocated_height(widget);

    /* Background */
    cairo_set_source_rgb(cr, 1, 1, 1);
    cairo_paint(cr);

    /* Compute world <-> screen transforms:
     * screen_x = width/2 + g_offset_x + x*scale_x
     * screen_y = height/2 + g_offset_y - y*scale_y
     */

    /* Prepare the math function using tinyexpr */
    double x;
    int err;
    te_variable vars[] = { {"x", &x} };
    te_expr *expr = te_compile(function_text, vars, 1, &err);

    if (!expr) {
        /* Display error message and caret location */
        cairo_set_source_rgb(cr, 0.9, 0.9, 0.9);
        cairo_paint(cr);

        cairo_set_source_rgb(cr, 1, 0.2, 0.2);
        cairo_select_font_face(cr, "Sans", CAIRO_FONT_SLANT_NORMAL, CAIRO_FONT_WEIGHT_BOLD);
        cairo_set_font_size(cr, 14);
        cairo_move_to(cr, 10, 24);
        cairo_show_text(cr, "Error: could not parse expression");

        if (err > 0 && err < (int)strlen(function_text)) {
            cairo_set_font_size(cr, 12);
            cairo_move_to(cr, 10, 44);
            cairo_show_text(cr, function_text);
            /* draw caret under the error position roughly */
            cairo_set_source_rgb(cr, 1, 0.2, 0.2);
            double cx = 10 + err * 7; /* crude fixed-width guess */
            cairo_move_to(cr, cx, 48);
            cairo_line_to(cr, cx + 6, 48);
            cairo_stroke(cr);
        }

        return FALSE;
    }

    /* Draw grid */
    cairo_set_line_width(cr, 1);

    /* Vertical grid/ticks */
    double math_x_min = (-width/2.0 - g_offset_x) / g_scale_x;
    double math_x_max = ( width/2.0 - g_offset_x) / g_scale_x;
    double math_y_min = (-height/2.0 + g_offset_y) / g_scale_y;
    double math_y_max = ( height/2.0 + g_offset_y) / g_scale_y;

    double tick_x = nice_tick_spacing(g_scale_x, 80.0);
    double tick_y = nice_tick_spacing(g_scale_y, 60.0);

    /* light grid lines */
    cairo_set_source_rgb(cr, 0.9, 0.9, 0.95);
    for (double tx = floor(math_x_min / tick_x) * tick_x; tx <= math_x_max; tx += tick_x) {
        double px = width/2.0 + g_offset_x + tx * g_scale_x;
        cairo_move_to(cr, px, 0);
        cairo_line_to(cr, px, height);
    }
    for (double ty = floor(math_y_min / tick_y) * tick_y; ty <= math_y_max; ty += tick_y) {
        double py = height/2.0 + g_offset_y - ty * g_scale_y;
        cairo_move_to(cr, 0, py);
        cairo_line_to(cr, width, py);
    }
    cairo_stroke(cr);

    /* Axes (darker) */
    cairo_set_source_rgb(cr, 0.1, 0.1, 0.12);
    cairo_set_line_width(cr, 2);
    double x0 = width/2.0 + g_offset_x;
    double y0 = height/2.0 + g_offset_y;
    /* x axis */
    cairo_move_to(cr, 0, y0);
    cairo_line_to(cr, width, y0);
    /* y axis */
    cairo_move_to(cr, x0, 0);
    cairo_line_to(cr, x0, height);
    cairo_stroke(cr);

    /* Axis arrows */
    double ah = 10; /* arrow head size */
    /* +x arrow */
    cairo_move_to(cr, width - 12, y0 - 6);
    cairo_line_to(cr, width - 2, y0);
    cairo_line_to(cr, width - 12, y0 + 6);
    /* +y arrow */
    cairo_move_to(cr, x0 - 6, 12);
    cairo_line_to(cr, x0, 2);
    cairo_line_to(cr, x0 + 6, 12);
    cairo_stroke(cr);

    /* Draw ticks and labels */
    cairo_select_font_face(cr, "Sans", CAIRO_FONT_SLANT_NORMAL, CAIRO_FONT_WEIGHT_NORMAL);
    cairo_set_font_size(cr, 10);
    cairo_set_source_rgb(cr, 0, 0, 0);
    for (double tx = floor(math_x_min / tick_x) * tick_x; tx <= math_x_max; tx += tick_x) {
        double px = width/2.0 + g_offset_x + tx * g_scale_x;
        cairo_move_to(cr, px, y0 - 4);
        cairo_line_to(cr, px, y0 + 4);
        /* label */
        char buf[64];
        snprintf(buf, sizeof(buf), "%g", tx);
        cairo_move_to(cr, px + 2, y0 + 14);
        cairo_show_text(cr, buf);
    }
    for (double ty = floor(math_y_min / tick_y) * tick_y; ty <= math_y_max; ty += tick_y) {
        double py = height/2.0 + g_offset_y - ty * g_scale_y;
        cairo_move_to(cr, x0 - 4, py);
        cairo_line_to(cr, x0 + 4, py);
        char buf[64];
        snprintf(buf, sizeof(buf), "%g", ty);
        cairo_move_to(cr, x0 + 6, py - 2);
        cairo_show_text(cr, buf);
    }
    cairo_stroke(cr);

    /* Plot the function in red */
    cairo_set_source_rgb(cr, 1, 0, 0);
    cairo_set_line_width(cr, 2);

    gboolean have_started = FALSE;
    double last_py = 0.0;
    for (int px = 0; px < width; px++) {
        x = (px - width/2.0 - g_offset_x) / g_scale_x;  /* pixel -> math x */
        double y = te_eval(expr);
        if (!isfinite(y)) {
            have_started = FALSE; /* break the path */
            continue;
        }
        double py = height/2.0 + g_offset_y - y * g_scale_y; /* math y -> pixel y */

        if (!have_started) {
            cairo_move_to(cr, px, py);
            have_started = TRUE;
        } else {
            /* avoid drawing huge lines when function jumps out of view */
            if (isfinite(last_py) && fabs(py - last_py) < height * 1.5)
                cairo_line_to(cr, px, py);
            else
                cairo_move_to(cr, px, py);
        }
        last_py = py;
    }
    cairo_stroke(cr);

    te_free(expr);

    /* Draw function string in corner */
    cairo_set_source_rgb(cr, 0, 0, 0);
    cairo_set_font_size(cr, 12);
    cairo_move_to(cr, 10, 16);
    cairo_show_text(cr, "f(x) = ");
    cairo_move_to(cr, 60, 16);
    cairo_show_text(cr, function_text);

    return FALSE;
}

static void on_function_enter(GtkEntry *entry, gpointer drawing_area) {
    const char *text = gtk_entry_get_text(entry);
    strncpy(function_text, text, sizeof(function_text));
    function_text[sizeof(function_text)-1] = '\0';
    gtk_widget_queue_draw(GTK_WIDGET(drawing_area));
}

/* Event handlers for interaction */
static gboolean on_button_press(GtkWidget *widget, GdkEventButton *event, gpointer data) {
    if (event->button == GDK_BUTTON_PRIMARY) {
        g_dragging = TRUE;
        g_last_x = event->x;
        g_last_y = event->y;
        return TRUE;
    }
    return FALSE;
}

static gboolean on_button_release(GtkWidget *widget, GdkEventButton *event, gpointer data) {
    if (event->button == GDK_BUTTON_PRIMARY) {
        g_dragging = FALSE;
        return TRUE;
    }
    return FALSE;
}

static gboolean on_motion(GtkWidget *widget, GdkEventMotion *event, gpointer data) {
    if (!g_dragging) return FALSE;
    double dx = event->x - g_last_x;
    double dy = event->y - g_last_y;
    g_offset_x += dx;
    g_offset_y += dy;
    g_last_x = event->x;
    g_last_y = event->y;
    gtk_widget_queue_draw(widget);
    return TRUE;
}

static gboolean on_scroll(GtkWidget *widget, GdkEventScroll *event, gpointer data) {
    int width = gtk_widget_get_allocated_width(widget);
    int height = gtk_widget_get_allocated_height(widget);
    double mouse_x = event->x;
    double mouse_y = event->y;

    double old_sx = g_scale_x;
    double old_sy = g_scale_y;

    double factor = (event->direction == GDK_SCROLL_UP) ? 1.12 : 0.89;
    if (event->direction == GDK_SCROLL_SMOOTH) {
        /* For smooth scroll we can still use delta */
        if (event->delta_y < 0) factor = 1.02; else factor = 0.98;
    }
    g_scale_x *= factor;
    g_scale_y *= factor;
    if (g_scale_x < 1e-3) g_scale_x = 1e-3;
    if (g_scale_y < 1e-3) g_scale_y = 1e-3;

    /* Adjust offsets so that zoom is centered on the mouse position */
    double mx = (mouse_x - width/2.0 - g_offset_x) / old_sx; /* math coord before */
    double my = (height/2.0 + g_offset_y - mouse_y) / old_sy; /* math coord before */
    g_offset_x = mouse_x - width/2.0 - mx * g_scale_x;
    g_offset_y = mouse_y - height/2.0 + my * g_scale_y;

    gtk_widget_queue_draw(widget);
    return TRUE;
}

GtkWidget *create_graph_widget(GCallback back_callback, gpointer user_data) {
    GtkWidget *vbox = gtk_box_new(GTK_ORIENTATION_VERTICAL, 5);
    gtk_container_set_border_width(GTK_CONTAINER(vbox), 5);

    GtkWidget *entry = gtk_entry_new();
    gtk_entry_set_text(GTK_ENTRY(entry), function_text);
    gtk_box_pack_start(GTK_BOX(vbox), entry, FALSE, FALSE, 0);

    GtkWidget *drawing_area = gtk_drawing_area_new();
    gtk_widget_set_hexpand(drawing_area, TRUE);
    gtk_widget_set_vexpand(drawing_area, TRUE);
    gtk_box_pack_start(GTK_BOX(vbox), drawing_area, TRUE, TRUE, 0);

    /* Add Calculator button at the bottom */
    GtkWidget *button_box = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 0);
    GtkWidget *back_button = gtk_button_new_with_label("Calculator");
    gtk_widget_set_size_request(back_button, 120, 40);
    gtk_widget_set_halign(back_button, GTK_ALIGN_START);
    gtk_widget_set_name(back_button, "back-button");
    
    /* Add CSS class for styling */
    GtkStyleContext *sc = gtk_widget_get_style_context(back_button);
    gtk_style_context_add_class(sc, "back-button");
    
    g_signal_connect(back_button, "clicked", back_callback, user_data);
    gtk_box_pack_start(GTK_BOX(button_box), back_button, FALSE, FALSE, 10);
    gtk_box_pack_start(GTK_BOX(vbox), button_box, FALSE, FALSE, 5);

    /* Enable pointer and scroll events */
    gtk_widget_add_events(drawing_area, GDK_BUTTON_PRESS_MASK | GDK_BUTTON_RELEASE_MASK | GDK_POINTER_MOTION_MASK | GDK_SCROLL_MASK);

    g_signal_connect(drawing_area, "draw", G_CALLBACK(on_draw), NULL);
    g_signal_connect(entry, "activate", G_CALLBACK(on_function_enter), drawing_area);
    g_signal_connect(drawing_area, "button-press-event", G_CALLBACK(on_button_press), NULL);
    g_signal_connect(drawing_area, "button-release-event", G_CALLBACK(on_button_release), NULL);
    g_signal_connect(drawing_area, "motion-notify-event", G_CALLBACK(on_motion), NULL);
    g_signal_connect(drawing_area, "scroll-event", G_CALLBACK(on_scroll), NULL);

    return vbox;
}