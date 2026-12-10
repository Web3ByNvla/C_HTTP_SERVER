# C_HTTP_SERVER

![C](https://img.shields.io/badge/C-00599C?style=flat-square&logo=c&logoColor=white)
![Status](https://img.shields.io/badge/status-work%20in%20progress-orange?style=flat-square)
![Dependencies](https://img.shields.io/badge/dependencies-none-00e5a8?style=flat-square)

An HTTP server written **from scratch in C** using POSIX sockets, with no external libraries. The string and output helpers (`ft_strlen`, `ft_atoi`, `ft_putstr`) are rewritten by hand instead of relying on libc.

> 🚧 **Work in progress.** The server accepts TCP connections, reads requests and replies, but HTTP parsing and static file serving are not implemented yet. See the [roadmap](#roadmap).

## Why this project

To understand what sits *under* a web framework: how a browser talks to a server, what `accept()` really does, and what a raw request looks like. It is also a foundation for my next steps in networking and blockchain (P2P nodes, node APIs).

## Current status

- ✅ IPv4 TCP socket setup (`socket`, `bind`, `listen`, `accept`)
- ✅ Configurable port via command-line argument (1–65535), defaults to `8080`
- ✅ Reads the incoming request and prints it raw to standard output
- ✅ Replies with `HTTP/1.1 200 OK` and a `Content-Type: text/html` header
- ✅ Error handling: every system call's return value is checked
- ✅ Strict compilation: `-Wall -Wextra -Werror`
- ⏳ Request-line parsing, routing, static files, concurrency (see below)

## Build and run

```bash
make                  # builds ./http_server_c
./http_server_c       # listens on port 8080
./http_server_c 3000  # or on a port of your choice
```

In another terminal:

```bash
curl -i http://localhost:8080/hello
```

Response received:

```http
HTTP/1.1 200 OK
Content-Type: text/html
```

And on the server side, the raw request is printed:

```text
GET /hello HTTP/1.1
Host: localhost:8080
User-Agent: curl/8.5.0
Accept: */*
```

Other Makefile targets: `make clean` (removes object files) and `make re` (full rebuild).

## Project structure

```text
.
├── Makefile
├── include/
│   └── h_lybs.h     # constants, system includes, prototypes
└── srcs/
    ├── main.c       # socket setup, accept loop
    └── utils.c      # hand-written helpers (atoi, strlen, output, errors)
```

## How it works

```text
socket() ──► bind() ──► listen() ──► ┌──────────────────────────────┐
                                     │ accept() ─► read() ─► write()│ ◄─ loop
                                     │            ─► close()        │
                                     └──────────────────────────────┘
```

The server is currently **iterative**: it handles one client at a time. The `listen()` backlog is 128 connections.

## Roadmap

- [ ] Parse the request line (method, path, HTTP version)
- [ ] Send a real response body with `Content-Length`
- [ ] Serve static files (with `../` path traversal protection)
- [ ] Error responses: `400`, `404`, `405`, `500`
- [ ] Handle multiple clients (`fork`, threads or `poll`)
- [ ] Handle requests larger than the 2 KB buffer
- [ ] `SO_REUSEADDR` to restart the server without waiting
- [ ] Clean `SIGINT` / `SIGPIPE` handling
- [ ] Automated tests and GitHub Actions CI

## Known limitations

This server is **not** meant to be exposed to the Internet:

- it ignores the content of the request (every request gets the same response);
- only one client is served at a time;
- the request is read with a single `read()` capped at 2,047 bytes;
- an error on `accept()` or `read()` stops the whole server.

## What this project teaches me

Low-level network programming, the lifecycle of a socket, system-call error handling in C, and structuring a modular C project with a Makefile and strict flags.

## Author

**Guillaume-Ronan Novella** · student at 42 Auvergne-Rhône-Alpes · [GitHub](https://github.com/gonanmusic)
