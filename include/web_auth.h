/**
 * ================================================================
 *  FlexiLight
 * ================================================================
 *
 *  File:        web_auth.h
 *  Description: Web authentication helpers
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
#include <esp_system.h>
#include <mbedtls/sha256.h>

#include "app_settings.h"


namespace WebAuth
{
    inline String bytesToHex(
        const uint8_t *data,
        size_t length)
    {
        static const char hex[] =
            "0123456789abcdef";

        String result;

        result.reserve(
            length * 2);


        for (
            size_t i = 0;
            i < length;
            ++i)
        {
            result +=
                hex[
                    (data[i] >> 4) &
                    0x0F];

            result +=
                hex[
                    data[i] &
                    0x0F];
        }


        return result;
    }


    inline String generateSalt()
    {
        uint8_t salt[16];


        for (
            size_t i = 0;
            i < sizeof(salt);
            i += 4)
        {
            uint32_t randomValue =
                esp_random();


            size_t remaining =
                sizeof(salt) - i;


            size_t copyLength =
                remaining < 4
                    ? remaining
                    : 4;


            memcpy(
                salt + i,
                &randomValue,
                copyLength);
        }


        return
            bytesToHex(
                salt,
                sizeof(salt));
    }


    inline String hashPassword(
        const String &password,
        const String &salt)
    {
        /*
         * Stored value:
         *
         * SHA-256(
         *     salt + ":" + password
         * )
         *
         * The password itself is never written to NVS.
         */

        String input =
            salt +
            ":" +
            password;


        uint8_t digest[32];


        mbedtls_sha256_context context;

        mbedtls_sha256_init(
            &context);


        int result =
            mbedtls_sha256_starts_ret(
                &context,
                0);


        if (
            result == 0)
        {
            result =
                mbedtls_sha256_update_ret(
                    &context,
                    reinterpret_cast<
                        const unsigned char *>(
                        input.c_str()),
                    input.length());
        }


        if (
            result == 0)
        {
            result =
                mbedtls_sha256_finish_ret(
                    &context,
                    digest);
        }


        mbedtls_sha256_free(
            &context);


        if (
            result != 0)
        {
            return "";
        }


        return
            bytesToHex(
                digest,
                sizeof(digest));
    }


    inline bool hasPassword()
    {
        return
            settings.webAuthSalt.length() > 0 &&
            settings.webAuthHash.length() > 0;
    }


    inline bool isEnabled()
    {
        return
            settings.webAuthEnabled &&
            settings.webAuthUsername.length() > 0 &&
            hasPassword();
    }


    inline bool setPassword(
        const String &username,
        const String &password)
    {
        if (
            username.length() == 0 ||
            password.length() == 0)
        {
            return false;
        }


        String salt =
            generateSalt();


        String hash =
            hashPassword(
                password,
                salt);


        if (
            salt.length() == 0 ||
            hash.length() == 0)
        {
            return false;
        }


        settings.webAuthUsername =
    username;

settings.webAuthSalt =
    salt;

settings.webAuthHash =
    hash;


/*
 * Setting or changing the password does NOT automatically
 * enable web protection.
 *
 * This prevents the browser from being locked out immediately
 * after saving a new password.
 *
 * Protection is enabled separately by the user.
 */


return true;
    }


    inline bool verifyPassword(
        const String &password)
    {
        if (
            !hasPassword())
        {
            return false;
        }


        String candidate =
            hashPassword(
                password,
                settings.webAuthSalt);


        if (
            candidate.length() == 0)
        {
            return false;
        }


        return
            candidate ==
            settings.webAuthHash;
    }


    inline void disable()
    {
        settings.webAuthEnabled =
            false;
    }


    inline bool enable()
    {
        if (
            settings.webAuthUsername.length() == 0 ||
            !hasPassword())
        {
            settings.webAuthEnabled =
                false;

            return false;
        }


        settings.webAuthEnabled =
            true;

        return true;
    }


    inline void removePassword()
    {
        settings.webAuthEnabled =
            false;

        settings.webAuthSalt =
            "";

        settings.webAuthHash =
            "";
    }
}