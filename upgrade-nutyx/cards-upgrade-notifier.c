#include <glib-2.0/gio/gio.h>
#include <stdio.h>
#include <string.h>

#define CUN_UPDATES_ICON \
    "/usr/share/pixmaps/cards-upgrade-notifier-updates.png"

static int notify_ready(void)
{
    GError *error = NULL;
    GDBusConnection *connection;
    GVariant *result;
    GVariantBuilder hints;

    connection = g_bus_get_sync(G_BUS_TYPE_SESSION, NULL, &error);

    if (!connection) {
        fprintf(stderr, "Cannot connect to session bus: %s\n",
                error->message);
        g_error_free(error);
        return 1;
    }

    g_variant_builder_init(&hints, G_VARIANT_TYPE("a{sv}"));

    result = g_dbus_connection_call_sync(
        connection,
        "org.freedesktop.Notifications",
        "/org/freedesktop/Notifications",
        "org.freedesktop.Notifications",
        "Notify",
        g_variant_new("(susss@as@a{sv}i)",
            "NuTyX",
            0u,
            CUN_UPDATES_ICON,
            "NuTyX upgrades are ready",
            "Package upgrades have been downloaded successfully. "
            "They will be installed during the next shutdown.",
            g_variant_new_strv(NULL, 0),
            g_variant_builder_end(&hints),
            10000
        ),
        G_VARIANT_TYPE("(u)"),
        G_DBUS_CALL_FLAGS_NONE,
        -1,
        NULL,
        &error
    );

    if (!result) {
        fprintf(stderr, "Notification failed: %s\n",
                error->message);
        g_error_free(error);
        g_object_unref(connection);
        return 1;
    }

    g_variant_unref(result);
    g_object_unref(connection);

    return 0;
}

int main(int argc, char *argv[])
{
    if (argc != 2 || strcmp(argv[1], "ready") != 0) {
        fprintf(stderr, "Usage: %s ready\n", argv[0]);
        return 1;
    }

    return notify_ready();
}
