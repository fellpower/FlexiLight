/**
 * ================================================================
 *  FlexiLight
 * ================================================================
 *
 *  File:        web_interface.h
 *  Description: Web interface public API
 *
 *  Copyright (c) 2026 fellpower
 *
 *  Licensed under the MIT License.
 *
 * ================================================================
 */

#pragma once

class GrblParser;
class LedController;
class CoolingController;

void webInterfaceBegin(
    GrblParser *parser,
    LedController *ledController,
    CoolingController *coolingController);

void webInterfaceUpdate();
