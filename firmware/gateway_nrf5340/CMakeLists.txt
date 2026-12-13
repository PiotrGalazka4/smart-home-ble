cmake_minimum_required(VERSION 3.20.0)
find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})

project(gateway_nrf5340)

target_sources(app PRIVATE src/main.c src/gateway_service.c src/client_link.c src/sensor_observer.c)
