# QmqttClient

A lightweight MQTT desktop client built with Qt 6 and [qmqtt](https://github.com/emqx/qmqtt), featuring a dark-themed UI with support for connecting, subscribing, publishing, and real-time log display.

## Features

- Connect to any MQTT broker with configurable host, port, keep-alive interval, client ID, username, and password
- Subscribe / unsubscribe to topics with configurable QoS
- Publish messages to topics with configurable QoS and retain flag
- Real-time timestamped log panel showing all MQTT events
- Dark theme (Dracula-inspired) with a responsive layout that enforces a minimum window size to prevent text clipping

## Requirements

| Dependency | Version |
|------------|---------|
| Qt         | 6.x     |
| qmqtt      | master  |
| C++        | 17      |
| Build tool | qmake   |

## Build

1. Clone this repository and the [qmqtt](https://github.com/emqx/qmqtt) library:

```bash
git clone https://github.com/cjh2918630248-sketch/QmqttClient.git
git clone https://github.com/emqx/qmqtt.git
