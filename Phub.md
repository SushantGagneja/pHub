# HTTP Lab
## Product Requirements Document (PRD)

**Project:** HTTP Lab — A Mini HTTP/1.1 Server & Request Inspector  
**Version:** 1.0  
**Status:** Proposed  
**Project Type:** Educational Systems / Networking Project  
**Primary Language:** C++17  
**Target Platform:** macOS (initial development)  
**Estimated MVP Duration:** 2–3 days (8–12 focused development hours)  
**Repository:** `http-lab`

---

# 1. Product Overview

## 1.1 Product Vision

HTTP Lab is an educational networking application designed to demonstrate how HTTP communication works internally.

The application will consist of two primary components:

1. A lightweight HTTP/1.1 server implemented from scratch in C++ using low-level TCP socket APIs.
2. A web-based HTTP inspector that allows users to send requests to the server and inspect the resulting HTTP communication.

Unlike applications built using existing HTTP frameworks, HTTP Lab will implement the fundamental networking and HTTP processing mechanisms directly.

The project aims to bridge the gap between understanding HTTP theoretically and understanding how HTTP communication actually works at the network level.

## 1.2 Problem Statement

HTTP is commonly learned through abstractions such as Express.js, Flask, FastAPI, and other web frameworks.

These frameworks simplify server development but hide many underlying mechanisms, including:

- TCP socket creation and connection handling.
- Receiving and transmitting network data.
- HTTP request structure and parsing.
- HTTP response construction.
- Header processing.
- Message body framing.
- Request routing.
- HTTP status code generation.
- Client-server communication.

Consequently, developers may understand how to build APIs without understanding how the underlying HTTP protocol operates.

HTTP Lab addresses this problem by providing a working implementation of a basic HTTP server alongside an interface that exposes the request-response lifecycle.

## 1.3 Product Objectives

The project should achieve the following:

- Implement a functional TCP server using native socket APIs.
- Implement a basic HTTP/1.1 request parser.
- Implement an HTTP/1.1 response generator.
- Support common HTTP methods and status codes.
- Implement a basic route-handling mechanism.
- Allow users to send HTTP requests through a graphical interface.
- Display response headers, body, status and timing.
- Provide visibility into the communication process.
- Demonstrate the relationship between TCP and HTTP.

## 1.4 Success Criteria

The project will be considered successful when:

1. The server can accept TCP connections on a configurable port.
2. It can correctly parse supported HTTP requests.
3. It can generate valid HTTP responses.
4. It can handle GET and POST requests.
5. It can correctly respond to unknown routes.
6. It can serve its own frontend.
7. The frontend can send requests and display responses.
8. The implementation can be tested using curl.
9. The core functionality does not depend on an external HTTP server library.

---

# 2. Target Users

HTTP Lab is primarily intended for:

- Computer science students learning networking.
- Developers interested in backend engineering.
- Developers learning systems programming.
- Students studying HTTP and TCP/IP.
- Anyone interested in understanding how web servers operate internally.

The application is primarily an educational tool, not a production-grade web server.

---

# 3. Product Scope

## 3.1 MVP Features

The initial release must include:

| Feature | Description | Priority |
|---|---|---|
| TCP Server | Create and manage TCP connections | P0 |
| HTTP Parser | Parse incoming HTTP requests | P0 |
| HTTP Response Generator | Construct valid HTTP responses | P0 |
| Request Routing | Match requests to endpoints | P0 |
| GET Support | Handle GET requests | P0 |
| POST Support | Handle POST requests | P0 |
| Status Codes | Generate common HTTP status codes | P0 |
| Header Processing | Parse and generate HTTP headers | P0 |
| Body Processing | Handle request and response bodies | P0 |
| HTTP Inspector | Visualize requests and responses | P0 |
| Response Timing | Display request duration | P1 |
| Error Handling | Handle malformed and unsupported requests | P0 |

P0 means essential for MVP completion. P1 means desirable if time permits.

## 3.2 Out of Scope

The following are explicitly excluded from the initial MVP:

- HTTPS/TLS implementation.
- HTTP/2 and HTTP/3.
- WebSockets.
- Authentication and authorization.
- Database integration.
- Production-grade concurrency.
- Reverse proxy functionality.
- Distributed networking.
- File upload support.
- Advanced caching.
- Production deployment infrastructure.

These features may be considered in future versions.

---

# 4. Technology Stack

## 4.1 Backend

| Technology | Purpose |
|---|---|
| C++17 | Primary programming language |
| POSIX/BSD Sockets | TCP networking |
| CMake | Build configuration |
| Standard Template Library | Data structures and utilities |

No HTTP server framework or HTTP parsing library should be used in the core server.

The purpose is to implement HTTP parsing and response generation independently.

## 4.2 Frontend

| Technology | Purpose |
|---|---|
| HTML5 | Application structure |
| CSS3 | Styling and layout |
| JavaScript | HTTP request execution and interaction |
| Fetch API | Sending requests from the interface |

## 4.3 Development and Testing

| Tool | Purpose |
|---|---|
| Git | Version control |
| GitHub | Source code hosting |
| curl | HTTP request testing |
| Netcat | Raw TCP communication testing |
| CMake | Project compilation |
| CTest | Automated test execution |

## 4.4 Platform Requirements

Initial development will target macOS.

The server should use POSIX socket interfaces, with platform-specific socket operations isolated from the HTTP parsing logic.

A later release can introduce Windows support through Winsock.

---

# 5. System Architecture

## 5.1 High-Level Architecture

The application will follow this communication flow:

Browser / curl
↓
TCP Connection
↓
Socket Server
↓
HTTP Request Parser
↓
Request Router
↓
Route Handler
↓
HTTP Response Generator
↓
TCP Connection
↓
Browser / curl

The web interface will communicate with the same C++ server through HTTP.

The server will also serve the frontend's static files.

This avoids unnecessary cross-origin configuration in the initial implementation.

## 5.2 Component Responsibilities

### A. TCP Server

Responsible for:

- Creating the server socket.
- Configuring socket options.
- Binding to the requested address and port.
- Listening for incoming connections.
- Accepting client connections.
- Receiving incoming bytes.
- Sending response bytes.
- Closing connections.

### B. HTTP Request Parser

Responsible for:

- Extracting the request method.
- Extracting the request target.
- Identifying the HTTP version.
- Parsing headers.
- Detecting the end of the header section.
- Determining body length.
- Extracting the request body.
- Validating supported request formats.

### C. Request Router

Responsible for:

- Matching HTTP methods.
- Matching request paths.
- Selecting the appropriate handler.
- Returning 404 for unknown routes.
- Returning 405 for unsupported methods on known routes.

### D. HTTP Response Generator

Responsible for:

- Constructing status lines.
- Generating response headers.
- Calculating Content-Length.
- Adding the required blank line.
- Appending the response body.
- Serializing the response into bytes.

### E. Frontend Inspector

Responsible for:

- Allowing users to select HTTP methods.
- Accepting request URLs.
- Editing request headers.
- Accepting request bodies.
- Sending HTTP requests.
- Displaying response status.
- Displaying response headers.
- Displaying response bodies.
- Displaying request duration.

---

# 6. Functional Requirements

## FR-01: TCP Server Initialization

The server must:

1. Create an IPv4 TCP socket.
2. Configure SO_REUSEADDR.
3. Bind to a configurable port.
4. Start listening for connections.
5. Accept incoming client connections.

**Default port:** 8080.

The port should be configurable through command-line arguments.

Example:

`./http-lab-server --port 8080`

Acceptance criteria:

- The server starts successfully on an available port.
- The server reports its listening address.
- The server reports an understandable error if the port is unavailable.
- Multiple sequential client connections can be accepted.

## FR-02: TCP Data Reception

The server must receive raw bytes from connected clients.

Requirements:

- Use recv() to receive data.
- Handle partial reads.
- Handle client disconnections.
- Detect socket errors.
- Avoid assuming that one recv() call contains an entire HTTP message.

The server must accumulate incoming bytes until the complete supported HTTP request has been received.

## FR-03: HTTP Request Parsing

The server must support the basic HTTP/1.1 request format.

Example:

`GET /hello HTTP/1.1`

Headers:

`Host: localhost:8080`

`User-Agent: curl/8.0`

`Accept: */*`

An empty line separates headers from the optional request body.

The parser must extract:

- Method
- Request target
- HTTP version
- Headers
- Body

Suggested Request structure:

```cpp
struct Request {
    std::string method;
    std::string path;
    std::string version;

    std::map<std::string, std::string> headers;
    std::string body;
};
```

Additional parser requirements:

- Header names must be treated case-insensitively.
- Header values must preserve their content after surrounding whitespace is removed.
- Header names must be validated as HTTP token characters.
- Duplicate headers must not be silently overwritten where their semantics require preservation.
- Malformed request lines must produce an appropriate error response.
- Unsupported HTTP versions must not be processed as valid HTTP/1.1 requests.

For the MVP, chunked transfer encoding may return 501 Not Implemented. It must not be silently interpreted as an ordinary body.

## FR-04: HTTP Response Generation

The server must generate valid HTTP responses.

Example:

```http
HTTP/1.1 200 OK
Content-Type: text/plain
Content-Length: 12
Connection: close

Hello World!
```

The response generator must support:

- HTTP version.
- Status code.
- Status message.
- Headers.
- Response body.

Suggested Response structure:

```cpp
struct Response {
    int statusCode;
    std::string statusMessage;

    std::map<std::string, std::string> headers;
    std::string body;
};
```

Requirements:

- Calculate Content-Length using the response body's byte length.
- Ensure correct CRLF line endings.
- Include the required blank line between headers and body.
- Send the complete response even if send() transmits only part of the buffer.
- Avoid duplicate or conflicting framing headers.

## FR-05: HTTP Methods

The MVP must support:

### GET

Used to retrieve resources.

Example:

`GET /hello`

Expected response:

`200 OK`

### POST

Used to submit data.

Example:

`POST /echo`

Expected response:

Return the submitted body.

### Additional methods

The inspector may expose PUT, PATCH and DELETE as options, but the server is not required to implement their application semantics in the MVP.

Unsupported methods should return 501 if the server does not implement the method.

## FR-06: Request Routing

Implement a lightweight route-handling mechanism.

Required routes:

| Route | Method | Expected Response |
|---|---|---|
| /hello | GET | Hello World! |
| /about | GET | Server information |
| /echo | POST | Echo submitted body |
| /health | GET | Server health information |

Unknown routes must return:

`404 Not Found`

A known route accessed with an unsupported method must return:

`405 Method Not Allowed`

Where appropriate, include an Allow header identifying supported methods.

## FR-07: HTTP Status Codes

The server must support the following:

| Code | Status | Usage |
|---|---|---|
| 200 | OK | Successful request |
| 201 | Created | Resource created |
| 204 | No Content | Successful request without response body |
| 400 | Bad Request | Malformed request |
| 404 | Not Found | Unknown endpoint |
| 405 | Method Not Allowed | Unsupported method for route |
| 411 | Length Required | Missing required body length |
| 413 | Content Too Large | Body exceeds configured limit |
| 431 | Request Header Fields Too Large | Headers exceed configured limit |
| 500 | Internal Server Error | Unexpected server error |
| 501 | Not Implemented | Unsupported functionality |
| 505 | HTTP Version Not Supported | Unsupported HTTP version |

The server must not send a response body for 204 responses.

## FR-08: Request Body Handling

The server must:

- Support request bodies.
- Read bodies based on Content-Length.
- Handle bodies arriving in multiple TCP reads.
- Reject invalid Content-Length values.
- Enforce a configurable maximum body size.
- Avoid processing incomplete request bodies.

Initial maximum body size: 1 MB.

The MVP should support ordinary Content-Length framing only.

## FR-09: Static File Serving

The server must serve the frontend files from the public directory.

Required resources:

- index.html
- style.css
- script.js

The server must correctly assign MIME types for supported file extensions.

At minimum:

- HTML → text/html
- CSS → text/css
- JavaScript → text/javascript
- JSON → application/json
- Plain text → text/plain

File access must be restricted to the configured public directory. Path traversal attempts must be rejected.

## FR-10: HTTP Inspector Interface

The frontend must provide a basic request-building and response-inspection interface.

### Request Panel

Fields:

- HTTP method selector.
- URL input.
- Headers editor.
- Request body editor.
- Send button.

### Response Panel

Display:

- HTTP status code.
- Status message.
- Response headers.
- Response body.
- Response duration.

### Interaction Requirements

- The user can change the HTTP method.
- The user can modify the request URL.
- The user can add and remove headers.
- The user can submit JSON or plain-text bodies.
- The user can send a request.
- The response panel updates after the request completes.
- Network errors are displayed separately from HTTP error responses.

The UI should distinguish between a request that failed at the network level and a server that returned an HTTP error such as 404.

## FR-11: Request Timing

The frontend should measure request duration.

Use the browser's performance.now() API.

Display the elapsed time in milliseconds.

The measurement should represent the browser-observed request duration, not just server processing time.

Server-side processing time may be added separately as an optional feature.

---

# 7. Non-Functional Requirements

## NFR-01: Performance

- The server should handle ordinary local requests without noticeable delays.
- The implementation should avoid unnecessary memory allocations.
- Request buffers should have defined size limits.
- The server should not block indefinitely on incomplete requests.

## NFR-02: Reliability

- Invalid requests must not crash the server.
- Client disconnections must be handled safely.
- Socket errors must be handled.
- One malformed client request must not terminate the listening server.
- Resources must be released when connections close.

## NFR-03: Maintainability

- Separate networking, parsing, routing and response generation.
- Avoid placing all application logic inside main.cpp.
- Use meaningful class, function and variable names.
- Keep HTTP parsing independent from socket management.
- Use clear error handling.

## NFR-04: Security

Even though this is an educational application:

- Validate incoming request data.
- Restrict maximum request sizes.
- Prevent path traversal.
- Avoid arbitrary file access.
- Do not execute user-provided commands.
- Bind to localhost by default.
- Avoid unsafe memory operations.
- Do not trust incoming header values.
- Handle incomplete and malformed requests safely.

## NFR-05: Portability

The initial release targets macOS.

Core HTTP parsing and response-generation code should remain independent of operating-system-specific socket functionality.

---

# 8. Development Phases

The project will be developed incrementally.

Each phase must produce a working and testable component.

## PHASE 1 — Project Setup

**Estimated time: 30 minutes**

### Objectives

Establish the development environment and project structure.

### Tasks

1. Create the GitHub repository.
2. Initialize Git.
3. Set up CMake.
4. Configure C++17.
5. Create the source directories.
6. Create the initial executable.
7. Verify successful compilation.

### Deliverables

- Git repository.
- CMakeLists.txt.
- Initial source files.
- Successful build.

### Completion Criteria

The project compiles successfully using:

```bash
cmake -S . -B build
cmake --build build
```

---

## PHASE 2 — TCP Server Implementation

**Estimated time: 1–2 hours**

### Objectives

Implement the underlying TCP communication layer.

### Tasks

1. Create an IPv4 TCP socket using socket().
2. Configure socket options using setsockopt().
3. Bind the socket using bind().
4. Start listening using listen().
5. Accept connections using accept().
6. Receive bytes using recv().
7. Send bytes using send().
8. Close connected sockets properly.

### Implementation Requirements

Create a Server class responsible for socket management.

Suggested methods:

```cpp
class Server {
public:
    bool start(int port);
    void run();
    void stop();

private:
    int serverSocket;
    void handleClient(int clientSocket);
};
```

The server should initially handle connections sequentially.

Use a loop to accept multiple clients one after another.

### Testing

Start the server and connect using:

```bash
nc 127.0.0.1 8080
```

Send arbitrary text and verify that the server receives it.

### Deliverables

- Working TCP server.
- Socket lifecycle management.
- Terminal-based communication test.

### Completion Criteria

The server successfully accepts a connection, receives bytes and remains operational after the client disconnects.

---

## PHASE 3 — HTTP Request Parser

**Estimated time: 1–2 hours**

### Objectives

Transform raw TCP bytes into structured HTTP requests.

### Tasks

1. Understand HTTP request formatting.
2. Identify request-line boundaries.
3. Parse method, request target and version.
4. Identify the header section.
5. Parse header names and values.
6. Identify the end of headers.
7. Determine body length.
8. Read the complete body.
9. Validate the parsed request.
10. Handle malformed requests.

### Implementation Requirements

Create a RequestParser component.

Suggested interface:

```cpp
class RequestParser {
public:
    bool parse(
        const std::string& raw,
        Request& request
    );
};
```

The parser should be independently testable without opening a network socket.

Important: In the actual server, implement incremental buffering around the parser so that partial TCP reads are handled correctly.

### Testing

Test the parser using:

- Valid GET request.
- Valid POST request.
- Request containing multiple headers.
- Request containing a body.
- Missing request line.
- Invalid HTTP version.
- Invalid Content-Length.
- Incomplete request body.

### Deliverables

- Request structure.
- Request parser.
- Parser unit tests.

### Completion Criteria

Valid supported requests are correctly converted into Request objects, and malformed requests are rejected without crashing.

---

## PHASE 4 — HTTP Response Generator

**Estimated time: 1 hour**

### Objectives

Generate HTTP responses from structured response data.

### Tasks

1. Create the Response structure.
2. Implement status-line generation.
3. Implement header serialization.
4. Calculate Content-Length.
5. Add CRLF delimiters.
6. Append the response body.
7. Implement reliable socket transmission.

### Implementation Requirements

Create a ResponseBuilder or ResponseSerializer component.

Suggested interface:

```cpp
class ResponseBuilder {
public:
    std::string build(const Response& response);
};
```

The output must be valid HTTP/1.1 response formatting.

### Testing

Test:

- 200 OK.
- 404 Not Found.
- 400 Bad Request.
- Empty response body.
- JSON response.
- Plain-text response.
- Response containing special characters.

### Deliverables

- Response structure.
- Response serializer.
- Socket transmission logic.
- Response tests.

### Completion Criteria

curl can successfully receive and interpret responses generated by the server.

---

## PHASE 5 — Request Routing

**Estimated time: 1 hour**

### Objectives

Implement a basic routing mechanism.

### Tasks

1. Create a router component.
2. Register routes.
3. Match incoming methods and paths.
4. Execute matching handlers.
5. Generate 404 responses.
6. Generate 405 responses.
7. Add the required endpoints.

### Required Endpoints

GET /hello

Returns:

```text
Hello World!
```

GET /about

Returns server information.

GET /health

Returns a JSON health response.

POST /echo

Returns the submitted request body.

### Deliverables

- Router implementation.
- Route registration.
- Route handlers.
- Error responses.

### Completion Criteria

All four endpoints work correctly using curl.

---

## PHASE 6 — Frontend HTTP Inspector

**Estimated time: 2–3 hours**

### Objectives

Build a user-friendly interface for interacting with the server.

### Tasks

1. Create index.html.
2. Build the request editor.
3. Implement the method selector.
4. Implement URL input.
5. Implement header editing.
6. Implement body editing.
7. Implement the Send button.
8. Use Fetch API to send requests.
9. Display response status.
10. Display response headers.
11. Display response body.
12. Display request duration.
13. Handle network errors.

### Interface Layout

The interface should have two main panels.

**Request Panel**

- Method selector.
- URL field.
- Headers editor.
- Request body editor.
- Send button.

**Response Panel**

- Status code and status text.
- Response headers.
- Response body.
- Response time.

### Deliverables

- HTML interface.
- CSS styling.
- JavaScript request functionality.
- Working browser-to-server communication.

### Completion Criteria

A user can send GET and POST requests through the interface and inspect the responses.

---

## PHASE 7 — Integration and Testing

**Estimated time: 1–2 hours**

### Objectives

Verify that all components work together.

### Tasks

1. Test all endpoints.
2. Test GET and POST requests.
3. Test unknown routes.
4. Test invalid requests.
5. Test large request bodies.
6. Test incomplete requests.
7. Test client disconnections.
8. Test static file serving.
9. Test frontend interaction.
10. Verify response headers and status codes.

### Testing Tools

curl:

```bash
curl -v http://localhost:8080/hello
```

POST:

```bash
curl -v \
  -X POST \
  http://localhost:8080/echo \
  -H "Content-Type: application/json" \
  -d '{"message":"Hello HTTP Lab"}'
```

Unknown route:

```bash
curl -v http://localhost:8080/unknown
```

Netcat:

```bash
nc 127.0.0.1 8080
```

### Deliverables

- Integration test results.
- Bug fixes.
- Verified MVP.

### Completion Criteria

All mandatory functional requirements pass their tests.

---

## PHASE 8 — Documentation and Release

**Estimated time: 30–60 minutes**

### Objectives

Prepare the project for public presentation.

### Tasks

1. Write README.md.
2. Explain the project architecture.
3. Document installation requirements.
4. Document build instructions.
5. Document how to start the server.
6. Document available routes.
7. Add curl examples.
8. Add screenshots of the inspector.
9. Add a feature list.
10. Document current limitations.

### Deliverables

- Complete README.
- Architecture diagram.
- Screenshots.
- Build and usage instructions.
- Initial GitHub release.

### Completion Criteria

A new developer can clone, build, run and test HTTP Lab using the README alone.

---

# 9. HTTP Protocol Requirements and Technical Constraints

The implementation must distinguish between TCP communication and HTTP message semantics.

## 9.1 HTTP Message Structure

An HTTP request consists of:

- Request line.
- Header fields.
- Empty line.
- Optional message body.

An HTTP response consists of:

- Status line.
- Header fields.
- Empty line.
- Optional message body.

HTTP uses CRLF (`\r\n`) to delimit lines.

## 9.2 TCP Stream Handling

TCP does not preserve application-level message boundaries.

Therefore:

- One HTTP request may arrive across multiple recv() calls.
- Multiple requests may arrive in one recv() call.
- The server must buffer incoming bytes.
- The parser must identify complete HTTP messages.

For the MVP, use one request per connection and send `Connection: close` in responses.

Do not assume that TCP packets correspond to individual HTTP messages.

## 9.3 Message Framing

The MVP should support Content-Length-based message framing.

Requirements:

- Parse Content-Length.
- Validate its value.
- Read the exact declared number of body bytes.
- Enforce size limits.
- Reject conflicting Content-Length values.
- Reject unsupported Transfer-Encoding implementations explicitly.

Chunked transfer encoding and persistent connection support are future extensions.

## 9.4 Connection Management

The initial release will use:

- IPv4 TCP.
- Sequential connection handling.
- One request per connection.
- Connection closure after the response.

HTTP/1.1 normally uses persistent connections by default. This project deliberately uses connection closure to keep the first implementation manageable.

The server should still communicate its connection policy through the Connection response header.

---

# 10. Proposed Project Directory Structure

```text
http-lab/
│
├── src/
│   ├── main.cpp
│   │
│   ├── server/
│   │   ├── server.cpp
│   │   └── server.h
│   │
│   ├── http/
│   │   ├── request.cpp
│   │   ├── request.h
│   │   ├── response.cpp
│   │   ├── response.h
│   │   ├── parser.cpp
│   │   └── parser.h
│   │
│   ├── router/
│   │   ├── router.cpp
│   │   └── router.h
│   │
│   └── utils/
│       ├── socket_utils.cpp
│       └── socket_utils.h
│
├── public/
│   ├── index.html
│   ├── style.css
│   └── script.js
│
├── tests/
│   ├── parser_tests.cpp
│   ├── response_tests.cpp
│   └── router_tests.cpp
│
├── CMakeLists.txt
├── README.md
├── .gitignore
└── LICENSE
```

The directory structure can be adjusted as implementation progresses.

Avoid creating unnecessary abstractions before they are needed.

---

# 11. Testing Strategy

Testing will be divided into three categories.

## 11.1 Unit Testing

Test individual components independently.

| Component | Test |
|---|---|
| Request Parser | Valid request parsing |
| Request Parser | Invalid request handling |
| Response Builder | Response serialization |
| Router | Correct route matching |
| Router | Unknown route handling |

## 11.2 Integration Testing

Test the interaction between components.

Examples:

- TCP server receives a GET request.
- Parser extracts the request.
- Router identifies the route.
- Handler generates a response.
- Response builder serializes the response.
- TCP server transmits the response.

## 11.3 Manual Testing

Use curl and Netcat to test the server externally.

Verify:

- Response status.
- Response headers.
- Response body.
- Connection closure.
- Error handling.
- Request body handling.

---

# 12. Risks and Mitigation

| Risk | Mitigation |
|---|---|
| TCP partial reads | Implement buffered reads |
| Partial writes | Implement send-all logic |
| Malformed HTTP requests | Validate parser input |
| Incorrect body length | Use byte-based Content-Length |
| Server crashes | Add socket error handling |
| Infinite request waiting | Add timeouts and size limits |
| Path traversal | Restrict static file paths |
| CORS issues | Serve frontend from the same origin |
| Scope expansion | Keep HTTP/1.1 advanced features out of MVP |

---

# 13. Future Enhancements

These features should only be considered after the MVP works.

## Version 1.1 — HTTP Fundamentals

- PUT, PATCH and DELETE handling.
- Query parameter parsing.
- Improved error responses.
- More MIME types.
- JSON response formatting.
- Request history.
- Saved requests.

## Version 1.2 — HTTP/1.1 Features

- Persistent connections.
- Multiple requests per connection.
- Chunked transfer encoding.
- Keep-alive handling.
- Connection timeout management.
- HEAD and OPTIONS methods.

## Version 2.0 — Networking and Performance

- Multithreaded connection handling.
- Thread pool.
- Concurrent request processing.
- Benchmarking mode.
- Requests per second.
- Average, P50, P95 and P99 latency.
- Server-side request timing.

## Version 3.0 — Advanced Networking

- HTTPS/TLS using a TLS library.
- Reverse proxy functionality.
- Basic load balancing.
- Response caching.
- HTTP/2 exploration.
- Network traffic visualization.

These are independent extensions, not requirements for the initial project.

---

# 14. GitHub Repository Requirements

The repository should include:

- Descriptive README.
- Clear installation instructions.
- Build instructions.
- Architecture diagram.
- Screenshots.
- API endpoint documentation.
- Testing instructions.
- Known limitations.
- License.

Suggested repository description:

"An educational HTTP/1.1 server and request inspector built from scratch in C++ using native TCP sockets. Explore HTTP requests, responses, headers, status codes and the underlying client-server communication process."

Suggested GitHub topics:

`http`, `http-server`, `http11`, `cpp`, `networking`, `sockets`, `systems-programming`, `educational-project`

---

# 15. Final MVP Acceptance Checklist

The project is ready for its first release when all of the following are satisfied:

### Networking
- [ ] TCP socket successfully created.
- [ ] Server binds to a configurable port.
- [ ] Server accepts connections.
- [ ] Server receives incoming bytes.
- [ ] Server handles partial reads and writes.
- [ ] Server closes connections safely.

### HTTP
- [ ] Request line parsed correctly.
- [ ] Headers parsed correctly.
- [ ] Request body parsed correctly.
- [ ] Content-Length validated.
- [ ] HTTP response generated correctly.
- [ ] CRLF formatting correct.
- [ ] Appropriate status codes returned.
- [ ] Unknown routes return 404.
- [ ] Unsupported route methods return 405.

### Application
- [ ] GET /hello works.
- [ ] GET /about works.
- [ ] GET /health works.
- [ ] POST /echo works.
- [ ] Frontend is served by the server.
- [ ] Inspector can send requests.
- [ ] Inspector displays responses.
- [ ] Inspector displays response timing.

### Quality
- [ ] Unit tests implemented.
- [ ] Integration tests completed.
- [ ] README documented.
- [ ] Architecture documented.
- [ ] Project builds successfully from a clean checkout.

---

# 16. Final Project Definition

HTTP Lab is a small educational networking application that implements a basic HTTP/1.1 server in C++ using native TCP socket APIs and provides a browser-based interface for sending and inspecting HTTP requests and responses.

The initial release focuses on the fundamentals of TCP communication, HTTP message parsing, response generation, routing and client-server interaction.

The primary measure of success is not the number of features implemented, but the depth of understanding demonstrated through the implementation.

**Core engineering principle: Build the protocol layer yourself. Do not hide it behind an existing HTTP framework.**

**MVP completion target: A working TCP-based HTTP server, a functional request inspector, automated tests and complete project documentation.**