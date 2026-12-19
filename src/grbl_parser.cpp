/**
 * ================================================================
 *  FlexiLight
 * ================================================================
 *
 *  WS2812 machine status lighting for grblHAL / FlexiHAL
 *
 *  File:        grbl_parser.cpp
 *  Description: grblHAL realtime status parser implementation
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

#include "grbl_parser.h"
#include "config.h"

#include <cstring>

GrblParser::GrblParser()
    : bufferIndex(0),
      currentState(MachineState::Disconnected),
      lastStatusTime(0),
      validStatusCount(0),
      invalidStatusCount(0)
{
    buffer[0] = '\0';
}

void GrblParser::processByte(char c)
{
    // A realtime status report starts with '<'.
    // Starting a new report also resets any incomplete data.
    if (c == '<')
    {
        if (bufferIndex != 0)
            ++invalidStatusCount;
        bufferIndex = 0;
        buffer[bufferIndex++] = c;
        return;
    }

    // Ignore everything until a status report has started.
    if (bufferIndex == 0)
    {
        return;
    }

    // Prevent buffer overflow.
    if (bufferIndex >= BUFFER_SIZE - 1)
    {
        bufferIndex = 0;
        ++invalidStatusCount;
        return;
    }

    buffer[bufferIndex++] = c;

    // grblHAL realtime status reports terminate with '>'.
    if (c == '>')
    {
        buffer[bufferIndex] = '\0';

        processLine();

        bufferIndex = 0;
    }
}

void GrblParser::processLine()
{
#if DEBUG_RAW_STATUS
    Serial.print("[RAW] ");
    Serial.println(buffer);
#endif

    MachineState newState = parseState(buffer);

    if (newState == MachineState::Unknown)
    {
        ++invalidStatusCount;
        return;
    }

    ++validStatusCount;
    lastStatusTime = millis();

    if (newState != currentState)
    {
        currentState = newState;

#if DEBUG_ENABLED
        Serial.print("[STATE] ");
        Serial.println(stateToString(currentState));
#endif
    }
}

MachineState GrblParser::parseState(const char *line)
{
    if (line == nullptr || line[0] != '<')
    {
        return MachineState::Unknown;
    }

    const char *stateStart = line + 1;
    const char *stateEnd = strchr(stateStart, '|');

    if (stateEnd == nullptr)
    {
        stateEnd = strchr(stateStart, '>');
    }

    if (stateEnd == nullptr)
    {
        return MachineState::Unknown;
    }

    size_t stateLength = stateEnd - stateStart;

    if (stateLength == 0 || stateLength >= 32)
    {
        return MachineState::Unknown;
    }

    char stateText[32];

    memcpy(stateText, stateStart, stateLength);
    stateText[stateLength] = '\0';

    if (strcmp(stateText, "Idle") == 0)
    {
        return MachineState::Idle;
    }

    if (strcmp(stateText, "Run") == 0)
    {
        return MachineState::Run;
    }

    if (strcmp(stateText, "Jog") == 0)
    {
        return MachineState::Jog;
    }

    // grblHAL may report Hold with a substate,
    // for example Hold:0 or Hold:1.
    if (strncmp(stateText, "Hold", 4) == 0)
    {
        return MachineState::Hold;
    }

    if (strcmp(stateText, "Home") == 0)
    {
        return MachineState::Home;
    }

    // Door may also contain a substate,
    // for example Door:0, Door:1, etc.
    if (strncmp(stateText, "Door", 4) == 0)
    {
        return MachineState::Door;
    }

    if (strcmp(stateText, "Alarm") == 0)
    {
        return MachineState::Alarm;
    }

    if (strcmp(stateText, "Check") == 0)
    {
        return MachineState::Check;
    }

    if (strcmp(stateText, "Sleep") == 0)
    {
        return MachineState::Sleep;
    }

    if (strcmp(stateText, "Tool") == 0)
    {
        return MachineState::Tool;
    }

    return MachineState::Unknown;
}

MachineState GrblParser::getState() const
{
    return currentState;
}

unsigned long GrblParser::getLastStatusTime() const
{
    return lastStatusTime;
}

uint32_t GrblParser::getValidStatusCount() const
{
    return validStatusCount;
}

uint32_t GrblParser::getInvalidStatusCount() const
{
    return invalidStatusCount;
}

const char *GrblParser::stateToString(MachineState state)
{
    switch (state)
    {
    case MachineState::Disconnected:
        return "DISCONNECTED";

    case MachineState::Idle:
        return "IDLE";

    case MachineState::Run:
        return "RUN";

    case MachineState::Jog:
        return "JOG";

    case MachineState::Hold:
        return "HOLD";

    case MachineState::Home:
        return "HOME";

    case MachineState::Door:
        return "DOOR";

    case MachineState::Alarm:
        return "ALARM";

    case MachineState::Check:
        return "CHECK";

    case MachineState::Sleep:
        return "SLEEP";

    case MachineState::Tool:
        return "TOOL";

    default:
        return "UNKNOWN";
    }
}
