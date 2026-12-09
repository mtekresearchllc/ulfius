# Ulfius HTTP Framework

This repository is the MTEK Research continuation of Ulfius, a C HTTP and
WebSocket framework. Contributions and bug reports are welcome through this
repository's [issues](https://github.com/mtekresearchllc/ulfius/issues) and
[pull requests](https://github.com/mtekresearchllc/ulfius/pulls).

## What changed in 3.0.0

Ulfius 3.0.0 drops two dependencies with archived upstream repositories,
[Yder](https://github.com/babelouest/yder) and [Orcania](https://github.com/babelouest/orcania).

- **Logging.** Applications can route Ulfius diagnostics to their own logger
  with `ulfius_set_log_callback()`.
- **Memory management.** Ulfius uses the C allocator by default and provides
  `u_set_alloc_funcs()` for applications
  that supply their own allocator.

Applications upgrading from 2.7 must rebuild against `libulfius.so.3.0`.
See the [upgrade guide](CHANGELOG.md#upgrading-from-27) for migration examples
and instructions for checking which library your application loads.

## Overview

Based on [GNU Libmicrohttpd](https://www.gnu.org/software/libmicrohttpd/) for the backend web server, [Jansson](http://www.digip.org/jansson/) for the json manipulation library, and [Libcurl](http://curl.haxx.se/libcurl/) for the http/smtp client API.

Used to facilitate creation of web applications in C programs with a small memory footprint, as in embedded systems applications.

You can create webservices in HTTP or HTTPS mode, stream data, or implement server websockets.

## Hello World! example application

The source code of a hello world using Ulfius is the following:

```C
/**
 * test.c
 * Small Hello World! example
 * to compile with gcc, run the following command
 * gcc -o test test.c -lulfius
 */
#include <stdio.h>
#include <ulfius.h>

#define PORT 8080

/**
 * Callback function for the web application on /helloworld url call
 */
int callback_hello_world (const struct _u_request * request, struct _u_response * response, void * user_data) {
  ulfius_set_string_body_response(response, 200, "Hello World!");
  return U_CALLBACK_CONTINUE;
}

/**
 * main function
 */
int main(void) {
  struct _u_instance instance;

  // Initialize instance with the port number
  if (ulfius_init_instance(&instance, PORT, NULL, NULL) != U_OK) {
    fprintf(stderr, "Error ulfius_init_instance, abort\n");
    return(1);
  }

  // Endpoint list declaration
  ulfius_add_endpoint_by_val(&instance, "GET", "/helloworld", NULL, 0, &callback_hello_world, NULL);

  // Start the framework
  if (ulfius_start_framework(&instance) == U_OK) {
    printf("Start framework on port %d\n", instance.port);

    // Wait for the user to press <enter> on the console to quit the application
    getchar();
  } else {
    fprintf(stderr, "Error starting framework\n");
  }
  printf("End framework\n");

  ulfius_stop_framework(&instance);
  ulfius_clean_instance(&instance);

  return 0;
}
```

## Main features

### Webservice

- Create a webservice in a separate thread, the endpoint is identified by its method (ex: `GET`, `POST`, `PUT`, `DELETE`, etc.) and its URL path with its optional parameters (ex: `/api/doc/@id`). The webservice is executed in a callback function.

- Stream large amount of data with a reduced memory footprint.

- Websocket service, the websocket messages exchange is executed in dedicated callback functions.

### Client requests

- Client http[s] and smtp requests execution, the response is parsed in a dedicated structure.

- Client websocket request execution, the websocket messages exchange is executed in dedicated callback functions.

### Websockets

WebSocket sends are synchronous and hold the connection's write lock until the
frame finishes or fails. Non-blocking writes retry temporary backpressure;
10 seconds without sending any bytes disconnects the connection and returns an
error. Builds may override `U_WEBSOCKET_WRITE_IDLE_SECONDS`. Each successful
write resets this idle timer, so it is not a total delivery deadline: a slowly
reading peer can keep a send active for longer. Avoid holding application-wide
locks across sends.

A close request cancels a write when it stalls; successful partial writes may
finish so a graceful CLOSE frame can follow. The idle timer cannot interrupt a
blocking system or TLS write. Ulfius client sockets currently remain blocking,
so this change does not provide a bounded client-send or client-shutdown time.


- Create a websocket service application

- Create websocket client application

- CLI to connect to a remote websocket: [uwsc](tools/uwsc)

## Installation

See [INSTALL.md](INSTALL.md) file for installation details

## Documentation

See [API.md](API.md) file for API documentation details

The [Ulfius reference documentation](https://mtekresearchllc.github.io/ulfius/)
is published for this continuation. See its version label when comparing it
with the source you use.

The [original upstream documentation](https://babelouest.github.io/ulfius/)
remains available as a historical reference; it does not include this
continuation's changes.

## Example programs source code

Example programs are available to understand the different functionalities available, see [example_programs](example_programs) folder for detailed sample source codes and documentation.

## Example callback functions

Example callback functions are available in the folder [example_callbacks](example_callbacks). The example callback functions available are:
- static file server: to provide static files of a specific folder
- oauth2 bearer: to check the validity of a Oauth2 bearer jwt token. Requires [libjwt](https://github.com/benmcollins/libjwt).

## Projects using Ulfius framework

- [Glewlwyd](https://github.com/babelouest/glewlwyd), a lightweight SSO server that provides OAuth2 and OpenID Connect authentication protocols
- [Le Biniou](https://biniou.net/), user-friendly yet powerful music visualization / VJing tool
- [Angharad](https://github.com/babelouest/angharad), House automation system for ZWave and other types of devices
- [Hutch](https://github.com/babelouest/hutch), a safe locker for passwords and other secrets, using JavaScript client side encryption only
- [Taliesin](https://github.com/babelouest/taliesin), a lightweight audio streaming server
- [Taulas Raspberry Pi Serial interface](https://github.com/babelouest/taulas/tree/master/taulas_raspberrypi_serial), an interface for Arduino devices that implement [Taulas](https://github.com/babelouest/taulas/) protocol, a house automation protocol for Angharad

## Questions and contributions

Please open an [issue](https://github.com/mtekresearchllc/ulfius/issues) or a
[pull request](https://github.com/mtekresearchllc/ulfius/pulls) in this repository.

For security vulnerabilities, follow [SECURITY.md](SECURITY.md) instead of
opening a public issue.

## Attribution and license

Ulfius was created and originally maintained by
[Nicolas Mora (babelouest)](https://github.com/babelouest), with contributions
from the original project's community. We thank Nicolas and those contributors
for building and maintaining the framework.

This continuation preserves the history and attribution of the
[original Ulfius repository](https://github.com/babelouest/ulfius), which was
archived in November 2026. MTEK Research maintains this continuation independently.

Ulfius remains licensed under the [GNU Lesser General Public License,
version 2.1](LICENSE). Existing copyright and license notices are retained.
