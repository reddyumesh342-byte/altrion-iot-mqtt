# Week 1 - MQTT Basics

## Objective
Understand MQTT publish/subscribe communication, brokers, topics, wildcards, and Quality of Service (QoS) using MQTTX.

## Tools and broker
- MQTT client: MQTTX Desktop
- Broker: `broker.emqx.io`
- Port: `1883`
- Protocol: MQTT over TCP
- Test data: simulated ESP32 temperature and humidity messages

## MQTT concepts
- **Publisher:** sends a message to a topic.
- **Broker:** receives publications and forwards them to matching subscribers.
- **Subscriber:** subscribes to a topic filter and receives matching messages.
- **Topic:** hierarchical message name, for example `altrion/umesh/temp`.

## Topic plan
- `altrion/umesh/temp` - temperature readings
- `altrion/umesh/humidity` - humidity readings
- `altrion/umesh/status` - device status
- `altrion/umesh/device/temp` - nested device temperature example

## Wildcards tested
- `altrion/umesh/+` - `+` matches exactly one topic level.
- `altrion/#` - `#` matches zero or more remaining topic levels and must be the final character in a subscription filter.

## QoS tested
- **QoS 0 - At most once:** no MQTT delivery acknowledgement; a message may be lost.
- **QoS 1 - At least once:** delivery is acknowledged; duplicates can occur.
- **QoS 2 - Exactly once:** MQTT's four-step handshake provides exactly-once delivery at the protocol level.

The MQTTX screenshots show the published and received messages with the selected QoS. They do not independently capture every QoS 2 handshake packet.

## Practical work completed
1. Connected MQTTX to the public test broker.
2. Subscribed to `altrion/umesh/temp`.
3. Published and received a JSON temperature message.
4. Tested the single-level `+` wildcard using a humidity topic.
5. Tested the multi-level `#` wildcard using a nested device topic.
6. Published and received messages using QoS 1 and QoS 2.

## What I learned
I learned how MQTT publishers, brokers, and subscribers communicate; how topic filters and wildcards route messages; and how QoS levels affect MQTT delivery guarantees.

## Evidence
See the `screenshots/` folder for the MQTTX connection, publish/subscribe, wildcard, QoS 1, and QoS 2 screenshots.

## Note
The broker is a shared public test service. These experiments use sample data only; do not publish private or sensitive information.
