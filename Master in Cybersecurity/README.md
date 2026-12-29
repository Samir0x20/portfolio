# Cybersecurity & Systems Portfolio

Portfolio repository for **Samir Azmar**, bringing together master's-level coursework and practical projects in cybersecurity, secure software, cloud infrastructure, networking, embedded systems, and low-level computing.

[![GitHub](https://img.shields.io/badge/GitHub-Samir0x20-181717?logo=github)](https://github.com/Samir0x20)

## About

This repository documents hands-on work completed during my cybersecurity master's studies. It includes complete applications, security experiments, laboratory exercises, technical reports, and implementation benchmarks.

My main areas of interest are:

- Application and infrastructure security
- Network defense and offensive security
- Secure software design and cryptography
- Cloud computing and distributed systems
- Embedded and IoT security
- Low-level systems, processor architecture, and performance engineering

## Featured Projects

### Dash and Crash

A secure full-stack dashcam platform with role-based access, encrypted video sharing, logging, email verification, two-factor authentication, and trusted-user workflows.

- **Stack:** Next.js, React, TypeScript, Prisma, SQLite, Express, Nginx
- **Security:** Certificate workflows, hybrid cryptography, authentication, input validation, secure deployment
- **Project:** [Source and documentation](MA1/Secure_software_design_and_web_security/dash-and-crash-main/)
- **Report:** [Project report](MA1/Secure_software_design_and_web_security/dash-and-crash-main/Computer_Project_Report_DashAndCrash.pdf)

<img src="MA1/Secure_software_design_and_web_security/dash-and-crash-main/screenshot.png" alt="Dash and Crash application screenshot" width="900">

### Cloud Microservices and Scalability

A containerized e-commerce system composed of independent services for users, products, cart, checkout, logs, storage, recommendations, and API routing. The project includes Docker Swarm, Azure Blob Storage, CouchDB, VM initialization, deployment scripts, and scalability testing.

- **Stack:** Docker, Docker Swarm, Azure, Node.js, JavaScript, Svelte, CouchDB
- **Project:** [Source and documentation](MA1/Cloud_Computing/project/)
- **Architecture report:** [Part 1](MA1/Cloud_Computing/project/report_part_1.pdf) | [Part 2](MA1/Cloud_Computing/project/report_part_2.pdf)

### Network Attack and Defense Laboratory

A Mininet-based enterprise network with implementations of attacks and corresponding nftables defenses.

- Network scanning and scan mitigation
- SSH and FTP brute-force attacks
- Reflected DDoS techniques
- ARP and DNS cache poisoning
- Basic firewall configuration

- **Stack:** Python, Mininet, Linux, nftables
- **Project:** [Source and documentation](MA1/Computer_System_Security/project-network-attacks/)

### Rainbow Table Password Cracking

A C++ implementation of rainbow-table generation and password recovery for alphanumeric passwords using SHA-256 chains and reduction functions.

- **Stack:** C++, SHA-256, multithreading
- **Project:** [Source and documentation](MA1/Secure_software_design_and_web_security/rainbow-table-attack-main/)
- **Technical report:** [Rainbow table report](MA1/Secure_software_design_and_web_security/rainbow-table-attack-main/rainbow.pdf)

### ESP32 Secure IoT Monitoring

An ESP32-based environment monitoring system that collects temperature and humidity data, encrypts MQTT payloads, and sends them to a Python server for storage and visualization.

- **Stack:** ESP32, Arduino C++, MQTT, Mosquitto, Python, AES-GCM
- **Project:** [Source and documentation](MA2/Mobile_and_wireless_networks/esp32_main/)

### SIMD Image Processing

An image-processing benchmark comparing scalar C implementations with SIMD-accelerated assembly. The release and debug builds were measured across several raw image formats.

- **Key result:** SIMD outperformed the scalar implementation by **2.47x to 5.13x** in release builds
- **Stack:** C, assembly, SSE/SIMD, GCC, NumPy
- **Benchmark:** [Benchmark report](MA2/Microprocessor_Achitecture/6/benchmark.md)
- **Implementation:** [SIMD lab](MA2/Microprocessor_Achitecture/6/SIMD/)

### TAR Extractor Fuzzer

A C fuzzing utility that generates malformed archives and invokes a tar extraction command with randomized inputs to test robustness and crash behavior.

- **Stack:** C, Linux, tar utilities
- **Project:** [Source](MA1/Computer_System_Security/fuzzer/)

## Technical Skills

| Area | Technologies and concepts |
|---|---|
| Languages | C, C++, Python, JavaScript, TypeScript, Assembly |
| Web | Next.js, React, Svelte, Node.js, Express, REST APIs |
| Security | Cryptography, TLS, authentication, MFA, nftables, threat analysis, fuzzing |
| Networks | TCP/IP, Mininet, MQTT, Wi-Fi, DNS, ARP, HTTP |
| Cloud and DevOps | Docker, Docker Swarm, Azure, Linux, Bash, Nginx |
| Data | SQLite, Prisma, CouchDB, PyCryptodome |
| Systems | RISC processors, pipelining, multithreading, SIMD, embedded systems |
| Tools | Git, GitHub, Make, Arduino IDE, Mosquitto, Wireshark |

## Repository Structure

```text
MA1/
├── Cloud_Computing/
├── Computer_System_Security/
│   ├── fuzzer/
│   └── project-network-attacks/
└── Secure_software_design_and_web_security/
    ├── dash-and-crash-main/
    └── rainbow-table-attack-main/

MA2/
├── Microprocessor_Achitecture/
└── Mobile_and_wireless_networks/
```

### Additional Laboratory Work

- [RISC processor labs](MA2/Microprocessor_Achitecture/1-2/) — sequential execution, assembly, arithmetic operations, and register behavior
- [TIS-100 and architecture exercises](MA2/Microprocessor_Achitecture/5/) — low-level parallel programming and programming puzzles
- [Multithreading lab](MA2/Microprocessor_Achitecture/7/) — threaded and fork-based image processing implementations
- [Buffer overflow study](MA1/Secure_software_design_and_web_security/BufferOverflow.pdf) — memory safety and exploitation concepts

## Academic Context

All coursework in this repository is organized by master's level and subject:

- **MA1:** Cloud computing, computer system security, secure software design, and web security
- **MA2:** Microprocessor architecture and mobile/wireless networks

Several projects contain original reports and academic deliverables alongside source code. Use the linked reports for methodology, architecture, experiment setup, and results.

## Notes

- This repository is intended as a technical portfolio and academic archive.
- Some projects depend on external hardware, virtual machines, domains, certificates, or laboratory infrastructure.
- Secrets and deployment credentials must be replaced with local environment variables before running or deploying any project.
