#define _POSIX_C_SOURCE 200809L
#include <libwebsockets.h>
#include <errno.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_MESSAGE_SIZE 4096
#define QUEUE_SIZE 8

struct message {
    /* libwebsockets needs space before the payload for frame headers. */
    unsigned char data[LWS_PRE + MAX_MESSAGE_SIZE];
    size_t length;
};

struct session {
    unsigned char incoming[MAX_MESSAGE_SIZE];
    size_t incoming_length;
    struct message outgoing[QUEUE_SIZE];
    unsigned int head;
    unsigned int count;
};

static volatile sig_atomic_t interrupted;
static struct lws_context *context;

static void on_signal(int signum)
{
    (void)signum;
    interrupted = 1;
}

/* Wake the service loop periodically so Ctrl+C also works while idle. */
static void wake_service(lws_sorted_usec_list_t *timer)
{
    if (!interrupted)
        lws_sul_schedule(context, 0, timer, wake_service, 250000);
}

static int close_with_reason(struct lws *wsi, enum lws_close_status status,
                             const char *reason)
{
    lws_close_reason(wsi, status, (unsigned char *)reason, strlen(reason));
    return -1;
}

static int echo_callback(struct lws *wsi, enum lws_callback_reasons reason,
                         void *user, void *in, size_t length)
{
    struct session *session = user;

    switch (reason) {
    case LWS_CALLBACK_ESTABLISHED:
        puts("Client connected");
        break;

    case LWS_CALLBACK_RECEIVE: {
        struct message *message;

        if (lws_frame_is_binary(wsi))
            return close_with_reason(wsi, LWS_CLOSE_STATUS_UNACCEPTABLE_OPCODE,
                                     "Text messages only");
        if (length > MAX_MESSAGE_SIZE - session->incoming_length)
            return close_with_reason(wsi, LWS_CLOSE_STATUS_MESSAGE_TOO_LARGE,
                                     "Maximum message size is 4096 bytes");

        if (length)
            memcpy(session->incoming + session->incoming_length, in, length);
        session->incoming_length += length;

        /* A message may arrive across multiple frames or receive callbacks. */
        if (!lws_is_final_fragment(wsi) || lws_remaining_packet_payload(wsi))
            break;
        if (session->count == QUEUE_SIZE)
            return close_with_reason(wsi, LWS_CLOSE_STATUS_POLICY_VIOLATION,
                                     "Outgoing queue is full");

        message = &session->outgoing[(session->head + session->count) % QUEUE_SIZE];
        message->length = session->incoming_length;
        memcpy(message->data + LWS_PRE, session->incoming, message->length);
        printf("Received (%zu bytes): %.*s\n", message->length,
               (int)message->length, (char *)session->incoming);
        session->incoming_length = 0;
        ++session->count;

        /* Backpressure keeps a fast sender from overflowing the queue. */
        if (session->count == QUEUE_SIZE)
            lws_rx_flow_control(wsi, 0);
        lws_callback_on_writable(wsi);
        break;
    }

    case LWS_CALLBACK_SERVER_WRITEABLE: {
        struct message *message;
        int written;

        if (!session->count)
            break;
        message = &session->outgoing[session->head];
        /* Only send from the writable callback, never directly on receive. */
        written = lws_write(wsi, message->data + LWS_PRE,
                            message->length, LWS_WRITE_TEXT);
        if (written < (int)message->length)
            return -1;
        printf("Sent (%zu bytes): %.*s\n", message->length,
               (int)message->length, (char *)message->data + LWS_PRE);
        session->head = (session->head + 1) % QUEUE_SIZE;
        if (session->count-- == QUEUE_SIZE)
            lws_rx_flow_control(wsi, 1);
        if (session->count)
            lws_callback_on_writable(wsi);
        break;
    }

    case LWS_CALLBACK_CLOSED:
        puts("Client disconnected");
        break;

    default:
        break;
    }
    return 0;
}

static const struct lws_protocols protocols[] = {
    { .name = "http", .callback = lws_callback_http_dummy },
    { .name = "demo-echo", .callback = echo_callback,
      .per_session_data_size = sizeof(struct session),
      .rx_buffer_size = MAX_MESSAGE_SIZE },
    { .name = NULL }
};

int main(int argc, char **argv)
{
    struct lws_context_creation_info info = {0};
    struct lws_http_mount mount = {
        .mountpoint = "/",
        .origin = ".",
        .def = "index.html",
        .origin_protocol = LWSMPRO_FILE,
        .mountpoint_len = 1
    };
    struct sigaction action = {0};
    lws_sorted_usec_list_t timer = {0};
    long port = 8080;
    int result = 0;

    if (argc > 3) {
        fprintf(stderr, "Usage: %s [port] [web-root]\n", argv[0]);
        return EXIT_FAILURE;
    }
    if (argc > 1) {
        char *end;
        errno = 0;
        port = strtol(argv[1], &end, 10);
        if (errno || end == argv[1] || *end || port < 1 || port > 65535) {
            fprintf(stderr, "Port must be a number between 1 and 65535\n");
            return EXIT_FAILURE;
        }
    }
    if (argc > 2)
        mount.origin = argv[2];

    action.sa_handler = on_signal;
    sigemptyset(&action.sa_mask);
    sigaction(SIGINT, &action, NULL);
    sigaction(SIGTERM, &action, NULL);
    setvbuf(stdout, NULL, _IOLBF, 0);
    lws_set_log_level(LLL_ERR | LLL_WARN, NULL);

    info.port = (int)port;
    info.iface = "127.0.0.1";
    info.protocols = protocols;
    info.mounts = &mount;
    info.options = LWS_SERVER_OPTION_VALIDATE_UTF8;
    info.uid = -1;
    info.gid = -1;
    context = lws_create_context(&info);
    if (!context) {
        fprintf(stderr, "Cannot start server on port %ld\n", port);
        return EXIT_FAILURE;
    }

    printf("Open http://127.0.0.1:%ld in your browser\n", port);
    puts("Press Ctrl+C to stop");
    lws_sul_schedule(context, 0, &timer, wake_service, 250000);
    while (!interrupted) {
        if (lws_service(context, 0) < 0) {
            result = interrupted ? 0 : 1;
            break;
        }
    }
    lws_sul_cancel(&timer);
    lws_context_destroy(context);
    return result ? EXIT_FAILURE : EXIT_SUCCESS;
}
