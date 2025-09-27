#include <gtk/gtk.h>
#include <stdio.h>

void on_add_clicked(GtkWidget *widget, gpointer data) {
    int a = 5, b = 3;
    int result = a + b;
    char buffer[50];
    sprintf(buffer, "Result: %d", result);
    gtk_label_set_text(GTK_LABEL(data), buffer);

    FILE *fp = fopen("log.txt", "a");
    fprintf(fp, "Added %d and %d = %d\n", a, b, result);
    fclose(fp);
}

int main(int argc, char *argv[]) {
    GtkWidget *window, *button, *label, *box;

    gtk_init(&argc, &argv);

    window = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    gtk_window_set_title(GTK_WINDOW(window), "GTK Calculator");
    gtk_container_set_border_width(GTK_CONTAINER(window), 10);
    gtk_window_set_default_size(GTK_WINDOW(window), 200, 100);

    box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 5);
    gtk_container_add(GTK_CONTAINER(window), box);

    label = gtk_label_new("Click to Add");
    gtk_box_pack_start(GTK_BOX(box), label, TRUE, TRUE, 0);

    button = gtk_button_new_with_label("Add 5 + 3");
    g_signal_connect(button, "clicked", G_CALLBACK(on_add_clicked), label);
    gtk_box_pack_start(GTK_BOX(box), button, TRUE, TRUE, 0);

    g_signal_connect(window, "destroy", G_CALLBACK(gtk_main_quit), NULL);
    gtk_widget_show_all(window);
    gtk_main();

    return 0;
}