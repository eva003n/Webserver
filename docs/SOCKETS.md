# Network socket
Software structure within a network node or computer network that enables sending and receiving data over the network.

An application programming interface defines the structure and properties of a socket for the networking architecture.

Created only during the lifetime of a particular process in a particular node.

A socket is identified by other host using its socket address which is the 3 tuple consisting of transport protocol, IP address and port number.

In simple terms a socket is an endpoints for communication between two programs running on a network.

Think of it as a communication portal – when two programs each create a socket, they can establish a connection and exchange data, regardless of whether they‘re running on the same computer or on devices halfway across the world.

Sockets are the foundation for nearly all network communication you encounter daily:
- Web browsers use sockets to fetch web pages
- Chat applications use sockets to exchange messages
- Email clients use sockets to send and receive emails
- Online games use sockets to synchronize player actions
- IoT devices use sockets to communicate with central servers

## OSI(open systems interconnection) and TCP/IP stack
Netwrok communication follows a layered approach. OSI defines 7 layers while TCP/IP simplifies then to 4 layers. Socket prohramming operates at the transport layer(layer 4) suing protocols like `TCP` and `UDP`
| **OSI Layer** | **TCP/IP Layer** | **Protocols** | **Socket Relevance** |
|---|---|---|---|
| Application | Application | HTTP, FTP, SMTP | Your application code |
| Presentation | Application | SSL/TLS | Encryption libraries |
| Session | Application | NetBIOS, RPC | Session management |
| Transport | Transport | TCP, UDP | **Socket API** |
| Network | Internet | IP, ICMP | IP addressing |
| Data Link | Network Access | Ethernet, Wi-Fi | Network drivers |
| Physical | Network Access | Cables, radio signals | Hardware |

## IP Addresses and Port Numbers
very device on a network has an IP address that identifies it. IPv4 addresses consist of four numbers separated by dots (e.g., 192.168.1.1), while IPv6 addresses use a longer hexadecimal format (e.g., 2001:0db8:85a3:0000:0000:8a2e:0370:7334).

Ports are numerical values (0-65535) that identify specific services or processes on a machine. When combined with an IP address, they create a complete address for a network service, known as a **socket address** or endpoint.

Ports `0-1023` are reserved for well-known services and typically require administrative privileges to use.

## Network Byte Order
Diffirent computer architectures store multi-byte values in diffrent orders(endianness).

To ensure consistency across different systems, network protocols use a standardized byte order called "network byte order" (big-endian).
 
Socket programming in C provides functions like htons() (host-to-network short) and ntohs() (network-to-host short) to handle these conversions.

## Socket Types and Communication Protocols
### 1. Stream socket(STREAM_SOCK)
Uses transmission control protocol and provides several features:
- **Connection based**: establishes a connection before data exvhange.
- **Reliable delivery**: esnires data arrives error free and in the correct order.
- **Flow control**: prevents overwhelming slow receivers with too much data.
- **Congestion control**: adapts to network conditions.

These characteristics make stream sockets ideal for applications where data integrity is critical, such as:

- Web browsers and servers
- File transfer applications
- Database connections
- Email clients and servers

### Datagram sockets(SOCK_DGRAM)
Uses the user datagram protocol and provides the following features:

**Connectionless**: No dedicated connection is established
**Unreliable**: No guarantee of delivery or ordering
- **Message-oriented**: Data is sent in discrete packets(separate independent units).
- **Lower overhead**: Minimal protocol overhead compared to TCP

These properties make datagram sockets suitable for:

- Real-time applications like video streaming
- Online gaming
- Voice over IP (VoIP)
- Simple network discovery protocols
- DNS queries

## Raw sockets
provide irect access to low level protocols, bypassing the protocol layer.

used for :
- Custom protocol development.
- Network monitoring tools.
- security applications
- ICMP applications(ping, traceroute).

> Raw sockets typically require administrative privileges and are used less frequently than TCP or UDP sockets.


