# logos-forum-minimal

A minimal scaffold for a decentralized forum built on the [Logos](https://logos.co) stack. Shows the full wiring of a `ui_qml` module — C++ backend, QtRemoteObjects IPC, QML view, Nix build — without application logic, so it's easy to fork and replace with your own domain.

## What this is

This is a **working Logos module** that loads in Basecamp. It demonstrates the structure needed for a forum-shaped module but intentionally keeps the backend logic as a stub (the calculator example from the template). The intent is to show the scaffolding cleanly before layering forum logic on top.

For a version with actual forum UI (post list, composer, topic subscriptions), see [logos-forum](https://github.com/lobsterscollide/logos-forum).

## Architecture

A full decentralised forum on Logos would be three modules talking over IPC:

```
Forum UI  (this repo — QML + C++ backend)
    ↓ QtRemoteObjects IPC
Forum App Backend  (C++ core module, owns post state)
    ↓ QtRemoteObjects IPC
Forum Comms  (C++ module wrapping logos-delivery)
    ↓
logos-delivery  (already ships in Basecamp)
    ↓ Network
```

V1 is ephemeral — posts delivered in real-time to subscribers, no persistence.
V2 would add logos-storage for history.

## Structure

```
logos-forum/
├── flake.nix               # Nix build — pulls logos-module-builder
├── metadata.json           # Module manifest (name, type, interface, category)
├── CMakeLists.txt          # CMake — uses LogosModule.cmake from the builder
└── src/
    ├── forum.rep           # QtRemoteObjects interface definition
    ├── forum_backend.h     # C++ backend class declaration
    ├── forum_backend.cpp   # C++ backend implementation (stub)
    └── qml/
        └── Main.qml        # QML view — consumes the backend via QTRO replica
```

## Building

Requires [logos-module-builder](https://github.com/logos-co/logos-module-builder) and Nix with flakes enabled.

```bash
nix build
```

Output is `result/` — a `.lgx` file loadable in Basecamp.

## Loading in Basecamp

1. Open Basecamp
2. Go to Settings → Modules → Load from file
3. Select `result/logos-forum-module.lgx`

## What's next

- Replace the `.rep` stub with real forum IPC (publishPost, subscribeTopic, posts list)
- Implement the App Backend module (owns post state, routes through Comms)
- Implement Forum Comms (wraps logos-delivery send/receive)
- Wire the three modules together in Basecamp

## References

- [logos-module-builder](https://github.com/logos-co/logos-module-builder) — template and CMake tooling
- [forum-sample-app](https://github.com/logos-co/forum-sample-app) — Logos' own reference architecture
- [logos-playground](https://github.com/jzaki/logos-playground) — zero-to-Logos guides
- [logos-docs / messaging](https://github.com/logos-co/logos-docs/tree/main/docs/messaging) — Delivery module API
