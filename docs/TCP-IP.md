
# Internet Protocol Suite (TCP/IP)

## 1. What is TCP/IP?

**TCP/IP (Transmission Control Protocol / Internet Protocol)** is a collection of communication protocols (rules) that allows computers and other devices to communicate over networks, including the internet.

It defines how data is:
- **Packetized** - Broken into smaller pieces called packets.
- **Addressed** - Given source and destination IP addresses.
- **Transmitted** - Sent across a network.
- **Routed** - Directed through different networks towards its destination.
- **Received** - Delivered to the destination device and application.

## 2. The Four Layers of TCP/IP

TCP/IP organizes network communication into four layers. Each layer has a specific responsibility.

| Layer | Responsibility | Example |
|---|---|---|
| Application | Provides communication between applications. | HTTP, DNS, SMTP |
| Transport | Handles communication between applications on different devices. | TCP, UDP |
| Internet | Handles IP addressing and routing packets between networks. | IP |
| Link | Handles communication between devices on the same network link. | Wi-Fi, Ethernet |

### Understanding Each Layer

1. **Application Layer**
   - Provides network services to applications.
   - Defines how applications exchange data.
   - Examples: HTTP, HTTPS, DNS, SMTP and FTP.

2. **Transport Layer**
   - Handles communication between applications on different devices.
   - Divides application data into smaller units for transmission.
   - Uses TCP or UDP.

3. **Internet Layer**
   - Handles logical addressing using IP addresses.
   - Determines how packets travel between different networks.
   - Uses IP.

4. **Link Layer**
   - Handles communication over a local network link.
   - Responsible for transmitting data through technologies such as Wi-Fi and Ethernet.

**Note:** Data moves down the layers when being sent and up the layers when being received.

## 3. Important TCP/IP Protocols

| Protocol | Layer | Responsibility |
|---|---|---|
| TCP (Transmission Control Protocol) | Transport | Provides reliable and ordered data delivery. |
| UDP (User Datagram Protocol) | Transport | Provides connectionless data delivery without guaranteeing delivery. |
| IP (Internet Protocol) | Internet | Handles IP addressing and packet routing. |

### TCP vs UDP

- **TCP:** Prioritizes reliable delivery. It ensures data arrives in order and retransmits lost data.
- **UDP:** Prioritizes low overhead and speed. It does not guarantee delivery or ordering.

## 4. Important Networking Concepts

- **Protocol:** A set of rules that devices follow when communicating.
- **Protocol Stack:** A collection of protocols working together across different layers to enable network communication.
- **IETF (Internet Engineering Task Force):** Organization responsible for developing and maintaining internet standards, including TCP/IP standards.
- **OSI Model:** A networking reference model that divides networking into seven layers, compared to TCP/IP's four layers.
- **DARPA:** US research agency that funded the early development of the internet architecture.

## 5. TCP/IP vs OSI Model

| TCP/IP Model | OSI Model |
|---|---|
| 4 layers | 7 layers |
| Application | Application, Presentation, Session |
| Transport | Transport |
| Internet | Network |
| Link | Data Link, Physical |

## 6. Key Takeaways

- TCP/IP is a collection of protocols that enables communication between devices over networks.
- It defines how data is packaged, addressed, transmitted, routed and received.
- It consists of four layers:
  1. Application - Communication between applications.
  2. Transport - Communication between applications on different devices.
  3. Internet - Addressing and routing between networks.
  4. Link - Communication over a local network link.
- TCP provides reliable and ordered delivery.
- UDP provides connectionless delivery without guaranteed delivery.
- IP handles addressing and routing.
- IETF maintains internet protocol standards.
- The OSI model has seven layers, while TCP/IP has four layers.
