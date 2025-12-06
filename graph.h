/* graph.h - simple API to create the graph window/widget from other code */
#ifndef GRAPH_H
#define GRAPH_H

#include <gtk/gtk.h>

/* Create and return a top-level window containing the interactive graph.
 * The caller (e.g. the calculator) should call gtk_widget_show_all() on the
 * returned window. The function does not call gtk_init() or gtk_main().
 */
GtkWidget *create_graph_widget(GCallback back_callback, gpointer user_data);

#endif /* GRAPH_H */
