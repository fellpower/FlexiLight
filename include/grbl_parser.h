/**
 * ================================================================
 *  FlexiLight
 * ================================================================
 *
 *  WS2812 machine status lighting for grblHAL / FlexiHAL
 *
 *  File:        grbl_parser.h
 *  Description: grblHAL realtime status parser interface
 *
 *  Copyright (c) 2026 fellpower
 *
 *  Licensed under the MIT License.
 *  See LICENSE file in the project root for full license information.
 *
 *  Project:
 *  https://github.com/fellpower/FlexiLight
 *
 * ================================================================
 */

#pragma once

#include <Arduino.h>

enum class MachineState
{
    Unknown,
    Disconnected,
    Idle,
    Run,
    Jog,
    Hold,
    Home,
    Door,
    Alarm,
    Check,
    Sleep,
    Tool
};

class GrblParser
{
public:
    GrblParser();

    void processByte(char c);

    MachineState getState() const;
    unsigned long getLastStatusTime() const;
    uint32_t getValidStatusCount() const;
    uint32_t getInvalidStatusCount() const;

    static const char *stateToString(MachineState state);

private:
    static const size_t BUFFER_SIZE = 256;

    char buffer[BUFFER_SIZE];
    size_t bufferIndex;

    MachineState currentState;
    unsigned long lastStatusTime;
    uint32_t validStatusCount;
    uint32_t invalidStatusCount;

    void processLine();
    MachineState parseState(const char *line);
};
