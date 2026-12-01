# Simple HTTP server in C

A minimal HTTP server written in C using only POSIX sockets. It listens on port 8080 and answers every `GET` request with the contents of `index.html`.

Built as a learning project to understand how sockets and HTTP work at a low level.

## Requirements

- Linux or macOS (on Windows, use WSL)
- A C compiler such as `gcc` or `clang`

## Build and run

From /src run:

```sh
gcc -o main main.c server.c
./main
```

Then open [http://localhost:8080](http://localhost:8080) in your browser, or test it from the terminal:

```sh
curl localhost:8080
```

`index.html` must be in the directory you run the server from. Stop the server with `Ctrl+C`.

## Changing the port

Edit this line near the top of `server.c` and recompile:

```c
#define MYPORT "8080"
```

Ports below 1024 require root privileges, so pick something above that.

## Changing the queue size

Edit this line near the top of `server.c` and recompile:

```c
#define BACKLOG 5
```
