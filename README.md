<div align="center">

# Towncat Library

### Amalgamated C++ Runtime Library

**Single implementation file · Strict memory control · Cross-platform**

![C++](https://img.shields.io/badge/C%2B%2B-11%2B-blue)
![Platform](https://img.shields.io/badge/platform-Windows%20%7C%20Linux%20%7C%20macOS-lightgrey)
![Dependencies](https://img.shields.io/badge/deps-STB%20image%20only-orange)
![License](https://img.shields.io/badge/license-MIT-green)

</div>

---

## About

`Towncat Library` is an **amalgamated C++ runtime library** shipped as a single implementation file: custom runtime primitives, allocators, exceptions, I/O, networking, image utilities, and audio parsing.

It started from wanting to write C++ without heavy STL dependencies—with full control over memory, predictable errors, and honest cross-platform behavior.

## Philosophy

- **Self-contained.** Strings, containers, allocators, exceptions, LZ4, IP parsing, filesystem, sockets, and threads. Only STB image is used for image loading/writing.
- **Allocators as first-class citizens.** Most components accept `tca::allocator*`—frame arenas, pools, `RWX` OS pages, or thread-local scopes.
- **Explicit errors and exceptions.** Exception hierarchy (`throwable -> exception -> runtime_exception -> ...`), `error_code`/`error_condition` with categories, `expected<T, E>`, and Win32-to-POSIX error mapping.
- **Cross-platform without `#ifdef` sprawl.** Platform macros (`JSTD_OS_*`, `JSTD_WIN_CODE`/`JSTD_UNIX_CODE`, `JSTD_DEBUG_CODE`) isolate OS differences in one place.
- **No magic.** Move-only handles, RAII, and explicit ownership.

## Features

### Core Language

- `tstring<TCHAR>` — allocator-aware string with **SSO** (inline buffer): `append`, `index_of`/`last_index_of`, `remove`, `replace`/`replace_all`, `starts_with`/`ends_with`, `trim`, `sub_string`, `compare_to`, and `hashcode`.
- `c_str` — lazy C-string wrapper with cached length and hash.
- `array`, `array_view`, `optional`, `expected<T, E>`, `pair`, and `numbers` (UB-free `float_to_uint_bits`).
- `date` — `localtime_s`/`localtime_r`, `now()`, `of_milliseconds()`, and comparisons.
- `random` — LCG + xorshift PRNG with `next<float/double/bool>`; thread-local `math::random()`.
- `smooth_noise` — `hash1d`/`hash2d`/`hash3d` for value noise.
- `properties` — `key=value` config with `#` comments, `save`/`load` over streams.

### Memory & Allocators

Unified `tca::allocator` interface with parent chaining (`base_allocator`):

| Allocator | Purpose |
| --- | --- |
| `malloc_free_allocator` | Thin wrapper over `malloc`/`realloc`/`free` |
| `null_allocator` | No-op stub, always returns `nullptr` |
| `os_allocator` | OS pages via `mmap` / `VirtualAlloc` with `READ`/`WRITE`/`EXEC` permissions |
| `linear_allocator` | Bump allocator with `reset()` and `print()` |
| `inline_linear_allocator<N>` | Linear allocator backed by a stack buffer |
| `arena_free_list_allocator` | Arena with an AVL free-block tree and `merge_all()` |
| `free_list_allocator` | Paged allocator with large-block handling and `compact()` |
| `pool_allocator` | Fixed-bucket pool (`bucket_size`, `count`) |
| `synchronized_allocator` | Mutex-guarded wrapper around any allocator |
| `scope_allocator` | Thread-local scope via `get_scoped_or_default()` |

Global entry points: `get_default_allocator()`, `set_default_allocator()`, `get_exception_allocator()`.

### I/O & Filesystem

- Streams: `istream`/`ostream`, `ifstream`/`ofstream`, `rafstream` (random-access: `seek`, `read<T>`/`write<T>`, `read_string`/`write_string`, `force(metadata)`), buffered `ibstream`/`obstream`, memory streams `imstream`/`omstream`, delegating `idstream`/`odstream`, `channel`, `basebuf`/`bytebuf`.
- `filesystem`: `exists`, `is_file`, `is_dir`, `length`, `last_modified`, `mkdir`/`mkdirs`, `create_new_file`, `remove`, `rename_to`, `can_read`/`write`/`execute`, `set_*`, `open`/`open_fd`/`close`, `runtime_path`, `count_files_in_directory`.
- `file`, `directory_iterator`, `directory_entry`, `file_filter`, and path utilities (`file_util::normalize`, `get_parent`, `get_name`, `list_files`).
- Windows UTF-8 <-> UTF-16 helpers (`utf::u8_to_u16`/`u16_to_u8`) and wide Win32 APIs (`GetFileAttributesW`, `CreateFileW`, `FindFirstFileW`).

### Networking

- `inet_context` — RAII wrapper over `WSAStartup`/`WSACleanup`.
- `inet_address` — IPv4/IPv6 with custom `ip_parser` (`::` compression), `as_ip4`/`as_ip6`, `as_in_addr`/`as_in6_addr`, DNS via `getaddrinfo`, `localhost()`, `hashcode`/`equals`/`to_string`.
- `socket_address`, `bsd_socket`, `socket_impl`, move-only `sock_handle`, and `socket_option`.
- Socket options: `TCP_NODELAY`, `SO_REUSEADDR`, `SO_BROADCAST`, `IP_TOS`, `SO_RCVBUF`/`SNDBUF`, `SO_OOBINLINE`, `SO_LINGER`, `SO_RCVTIMEO`/`SNDTIMEO`, `SO_KEEPALIVE`.
- `socket_error_string()` — WSA error lookup on Windows, `strerror` on Unix.

### Compression

- `compressor` / `decompressor` — base streaming interfaces.
- Native LZ4 implementation: `lz4_compressor` and `lz4_decompressor` with hash table, `extend_match`, `0xFF` length encoding, and 64 KB sliding window.

### Images

- `image` — owning pixel buffer (1/3/4 channels), `get_pixel`/`set_pixel`, `resize`, `lock()`.
- `imageio` — STB image + STB image_write wired to `istream`/`ostream` callbacks, custom allocator via `STBI_MALLOC`, `png`/`jpeg`/`tga`/`bmp` output.
- Mitchell-Netravali resize (`B = C = 1/3`) with premultiplied alpha handling.
- `image_tree` / `image_packer` — guillotine atlas packing, power-of-two scaling, UV generation, automatic doubling.

### Audio

- `wav_data` — RIFF/WAVE parser: `load_from(file/istream)`, `sampleRate`, `byteRate`, `numChannels`, `bits_per_sample`, `subchunk2Size`.

### Concurrency

- `thread` — `runnable`, `thread_state`, `get_id`, `get_name`, `join`, atomic thread counter.
- `mutex` — wrapper with `interrupted_exception` handling and `unique_lock`.
- Thread-safe `system::tsprintf`.

### Utilities

- Exception hierarchy (`throwable -> error/exception -> runtime_exception -> ...`), `throw_except<T>`, `make_except<T>`.
- `error_code`, `error_condition`, `error_category`, `generic_category()`, `system_category()` (`win32_to_posix_error`).
- `calltrace` (under `JSTD_ENABLE_CALLTRACE`), `system` (`current_time_millis`, `nano_time`, `error_string`, `tsprintf`), `logger`.

### Containers

| Container | Purpose |
| --- | --- |
| `array_list` | Array-based list |
| `linked_list` | Doubly linked list. Each node stores a pointer to the next and the previous element. |
| `hash_map` | Key-value hash table with average O(1) lookup, insertion, and erasure |
| `linked_hash_map` | Hash map that preserves insertion (or access) order using an intrusive/linked list |
| `hash_set` | Hash-based set of unique keys with average O(1) membership queries |
| `optional` | Nullable value wrapper that may or may not contain an initialized object without heap allocation |
| `pair` | Lightweight fixed-size tuple holding two heterogeneous values (`first()` and `second()`) |

## Architecture

```text
Towncat-Library/
├── include             # All .hpp files
|    └── ....
├── src                 # All .cpp files
|    └── ....
└── release
    ├── include         # All .hpp files
    ├── third_party     # Other licenses
    ├── LICENSE         # Towncal Library license
    └── libtc.cpp       # Amalgamated file implementation
```

1. **Platform** — `JSTD_OS_*`, `JSTD_WIN_CODE`/`JSTD_UNIX_CODE`, `os_allocator`.
2. **Memory** — `tca::allocator`, smart pointers.
3. **Core** — strings, arrays, exceptions, error handling, utilities.
4. **Modules** — I/O, networking, compression, graphics, and audio built on core and allocators.

## Quick Start

```bash
git clone https://github.com/Miracle-Masterpiece/Towncat-Cpp-Library.git
```

### Windows

```bash
clang++ -std=c++11 -O2 -I. main.cpp libtc.cpp -o app.exe -lws2_32
```

### Linux / macOS

```bash
clang++ -std=c++11 -O2 -I. main.cpp libtc.cpp -o app
```

## Requirements

- C++11-capable compiler (`std::atomic`, `std::thread`; `std::stacktrace` optional on C++23).
- Windows: Winsock2 (`-lws2_32`), `windows.h`.
- Linux/macOS: POSIX (`sys/mman.h`, `sys/stat.h`, `netinet/tcp.h`, `arpa/inet.h`).
- STB image / STB image_write — embedded in the amalgamation.

## Examples

### TCP Server

```cpp
#include <tc/net/socket.hpp>
#include <tc/net/inet.hpp> //for inet_context

using namespace tc;

int main() {
    inet_context inet_ctx;

    // Server socket (binds and listens on 0.0.0.0:25565)
    socket server(25565, 64);

    socket client;
    if (server.accept(client)) {
        client.set_blocking(false);
        char buf[1024];
        while (true) {
            std::size_t n = client.read(buf, sizeof(buf));
            if (n > 0) {
                client.write(buf, n);
            }
        }
    }

    client.close();
    server.close();
}
```

### Resize and Pack Atlas

```cpp
#include <tc/image/image.hpp>
#include <tc/imageio.hpp>
#include <tc/image/image_packer.hpp>

using namespace tc;

int main() {
    image src = imageio::load_image(file("./input.png"));
    image dst = src.resize(800, 600);
    imageio::write_image(file("./out.png"), dst, "png");

    image images[] = { src, dst };
    image_packer packer(images, 2, 1024, 1024);
    image atlas = packer.pack(1, 4);
    auto uvs = packer.get_uv();
    imageio::write_image(file("./atlas.png"), atlas, "png");
}
```

### LZ4 Compress & Decompress

```cpp
#include <tc/lz4_compressor.hpp>
#include <tc/lz4_decompressor.hpp>

using namespace tc;

int main() {
    const char* data = "The quick brown fox jumps over the lazy dog...";
    std::size_t len = std::strlen(data);

    char compressed[1 << 17];
    lz4_compressor comp;
    comp.set_input(data, len);
    std::size_t clen = comp.compress(compressed, sizeof(compressed));

    char restored[1 << 17];
    lz4_decompressor decomp;
    decomp.set_input(compressed, clen);
    std::size_t rlen = decomp.decompress(restored, sizeof(restored));
}
```

### Custom Allocator — Frame Arena

```cpp
#include <tc/arena_free_list_allocator.hpp>

using namespace tca;

int main() {
    char buffer[1 << 20];
    arena_free_list_allocator arena(buffer, sizeof(buffer), alignof(std::max_align_t));
    void* p1 = arena.allocate(128);
    void* p2 = arena.allocate(4096);
    arena.deallocate(p2);
    arena.deallocate(p1);
}
```

### Config via `properties`

```cpp
#include <tc/io/properties.hpp>
#include <tc/io/ifstream.hpp>
#include <tc/io/ofstream.hpp>

using namespace tc;

int main() {
    properties props;
    ifstream in(file("config.cfg"));
    props.load(in);
    const string& host = props.get("host");
    const string& port = props.get("port");
    ofstream out(file("backup.cfg"));
    props.save(out);
}
```