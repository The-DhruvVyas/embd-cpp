# WebSocket send / receive demo

A C server using libwebsockets and a browser client using the built-in
JavaScript WebSocket API. The server echoes each text message to the client
that sent it. Both the terminal and browser show sent and received messages.

## Build and run

On Debian / Ubuntu, install the build dependencies if needed:

```sh
sudo apt install build-essential pkg-config libwebsockets-dev
```

From the repository root:

```sh
make -C websocket
make -C websocket run
```

Open **http://127.0.0.1:8080**, click **Connect**, type a message, and click
**Send** or press Enter. The log shows `sent: hello` followed by
`received: hello`. Click **Disconnect** to close the connection; press
Ctrl+C in the terminal to stop the server.

Use a different port if necessary:

```sh
make -C websocket run PORT=9000
```

Or run the executable directly from the repository root, supplying the folder
containing the client page:

```sh
./build/websocket-server 8080 websocket
```

## How it works

- `server.c` serves `index.html` and handles the `demo-echo` WebSocket protocol
  on the same port. The listener binds to `127.0.0.1` for local use.
- `LWS_CALLBACK_RECEIVE` collects a complete text message and queues its echo.
  `LWS_CALLBACK_SERVER_WRITEABLE` sends the queued message with `lws_write()`.
- Each connection has its own bounded queue; receive flow pauses when it fills.
  Fragmented messages are assembled before echoing.
- `index.html` uses `WebSocket.send()` to send text and a `message` event handler
  to display responses. Multiple tabs can connect independently.
- The maximum message size is 4096 UTF-8 bytes. Larger messages close with code
  1009; binary messages close with code 1003. This local demo uses plain `ws://`.

See the [libwebsockets coding guide](https://libwebsockets.org/lws-api-doc-main/html/md_READMEs_README_coding.html)
for the writable-callback and send-buffer requirements used by the server.
