//------------------------------------------------------------------------------
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this
// file, You can obtain one at http://mozilla.org/MPL/2.0/.
//
// This file is part of project common-header.
//
// Copyright (c) 2026 WAGO GmbH & Co. KG
//------------------------------------------------------------------------------
//------------------------------------------------------------------------------
///  \file
///
///  \brief    URL encoding and decoding functions
///
///  \author   PEn : WAGO GmbH & Co. KG
//------------------------------------------------------------------------------
#ifndef INC_WC_URL_ENCODE_H_
#define INC_WC_URL_ENCODE_H_

//------------------------------------------------------------------------------
// include files
//------------------------------------------------------------------------------
#include <wc/std_includes.h>
#include <wc/assertion.h>
#include <wc/compiler.h>

#ifdef __cplusplus
#include <string>
#include <vector>
#include <stdexcept>
#endif // __cplusplus

#include <ctype.h>
#include <string.h>

//------------------------------------------------------------------------------
// defines; structure, enumeration and type definitions
//------------------------------------------------------------------------------

/// \def WC_URL_UNENCODED_MAX
/// Macro defining maximum safe length of unencoded strings.
///
/// \note Do not use directly but function
///       \link wc_get_max_url_unencoded_length \endlink instead.
///
/// \note Non ASCII characters may be encoded as UTF-8 byte sequences,
///       which may require up to 12 bytes per character.
///
/// \see wc_get_max_url_unencoded_length
#define WC_URL_UNENCODED_MAX                                    (SIZE_MAX / 12u)

/// \def WC_URL_ENCODED_MAX
/// Macro defining maximum length of encoded strings.
///
/// \note Do not use directly but function
///       \link wc_get_max_url_encoded_length \endlink instead.
///
/// \see wc_get_max_url_encoded_length
#define WC_URL_ENCODED_MAX                                       (SIZE_MAX - 1u)

//------------------------------------------------------------------------------
// function prototypes
//------------------------------------------------------------------------------
#ifdef __cplusplus
extern "C"
{
#endif // __cplusplus

    /// Encode URL-safe the given data into the provided buffer. 
    /// The buffer must be large enough to hold encoded data.
    ///
    /// \note Up to `12*n` chars are required to represent n chars.
    ///       See: \link wc_get_max_url_unencoded_length \endlink
    ///
    /// \note The resulting string DOES NOT include the null terminator. 
    ///       You may set it on your own by setting the last byte to '\0':
    ///       \code decoded[decoded_length] = '\0'; \endcode 
    ///
    /// \param string
    ///   The string/chars to be encoded.
    /// \param string_length 
    ///   The length of the string/chars to be encoded (without terminating null).
    /// \param encoded
    ///   The buffer to hold the URL-encoded representation of the string/chars.
    /// \param encoded_length
    ///   The length of the URL-encoded representation of the string/chars
    ///   (without terminating null) as encoding result.
    ///
    /// \return 
    ///   True on success. False otherwise.
    ///
    /// \see wc_url_encode
    /// \see wc_get_max_url_unencoded_length
    //------------------------------------------------------------------------------
    static inline bool wc_url_encode(char   const *string,
                                     size_t        string_length,
                                     char         *encoded,
                                     size_t       *encoded_length);

    /// Decode the given URL-encoded string into the provided buffer. 
    /// The buffer must be large enough to hold encoded data.
    ///
    /// \note At most `n` bytes are to be decoded from a URL-encoded string
    ///       with a length of n.
    ///       See: \link wc_get_max_url_encoded_length \endlink
    /// 
    /// \note The given string lenth must not include the null terminator. Set
    ///       the string length to the length of the string without.
    ///
    /// \param string
    ///   The URL-encoded string to be decoded.
    /// \param string_length 
    ///   The length of the URL-encoded string to be decoded (without terminating 
    ///   null).
    /// \param decoded
    ///   The buffer to hold the decoded string/chars.
    /// \param decoded_length
    ///   The length of the decoded string/chars (without terminating null)
    ///   as decoding result.
    /// \param strict
    ///   If true, the decoder will strictly enforce valid URL encoding and stops
    ///   with error otherwise (return false).
    ///
    /// \return 
    ///   True on success. False otherwise.
    ///
    /// \see wc_url_decode
    /// \see wc_get_max_url_encoded_length
    //------------------------------------------------------------------------------
    static inline bool wc_url_decode(char   const *string,
                                     size_t        string_length,
                                     char         *decoded,
                                     size_t       *decoded_length,
                                     bool          strict);

#ifdef __cplusplus
} // extern "C"
#endif // __cplusplus

//------------------------------------------------------------------------------
// Implementation
//------------------------------------------------------------------------------

// Converts a hex character to its integer value
static unsigned char from_hex(unsigned char c)
{
    if(isdigit(c))
    {
        return (c - (unsigned char)'0');
    }
    int const upper_c = toupper((int)c);
    if((upper_c >= (int)'A') && (upper_c <= (int)'F'))
    {
        return ((unsigned char)upper_c - (unsigned char)'A' + 10U);
    }
    return 255; // Mark invalid hex characters with a value > 15
}

// Converts an integer value to its hex character
static char to_hex(unsigned char code)
{
    // Use upper case characters for encoding as requested by
    // https://datatracker.ietf.org/doc/html/rfc3986#section-2.1
    static char const hex[] = "0123456789ABCDEF";
    return hex[code & 15U];
}

static inline bool wc_url_encode(char   const *string,
                                 size_t        string_length,
                                 char         *encoded,
                                 size_t       *encoded_length)
{
    WC_ASSERT_RETURN(string         != NULL, false);
    WC_ASSERT_RETURN(encoded        != NULL, false);
    WC_ASSERT_RETURN(encoded_length != NULL, false);
    *encoded_length = 0;

    for(size_t i = 0; i < string_length; ++i)
    {
        char const c = string[i];
        if(((c >= 0) && (isalnum(c) != 0)) || (c == '-') || (c == '_') || (c == '.') || (c == '~'))
        {
            encoded[(*encoded_length)++] = (char)c;
        }
        else
        {
            encoded[(*encoded_length)++] = '%';
            encoded[(*encoded_length)++] = to_hex((unsigned char)c >> 4U);
            encoded[(*encoded_length)++] = to_hex((unsigned char)c & 15U);
        }
    }
    return true;
}

// Implementation of an URL decoder, which is heavily inspired by:
// http://www.geekhideout.com/urlcode.shtml (Public Domain)
static inline bool wc_url_decode(char   const *string,
                                 size_t        string_length,
                                 char         *decoded,
                                 size_t       *decoded_length,
                                 bool          strict)
{
    WC_ASSERT_RETURN(string         != NULL, false);
    WC_ASSERT_RETURN(decoded        != NULL, false);
    WC_ASSERT_RETURN(decoded_length != NULL, false);
    *decoded_length = 0;

    for(size_t i = 0; i < string_length; ++i)
    {
        switch(string[i])
        {
        // Allow + to be used for space.
        case '+':
            decoded[(*decoded_length)++] = ' ';
            break;
        case '%':
            if((i + 2U) < string_length)
            {
                unsigned char const part_1 = from_hex((unsigned char)string[i+1U]);
                unsigned char const part_2 = from_hex((unsigned char)string[i+2U]);
                if((part_1 > 15U) || (part_2 > 15U)) // Invalid hex characters
                {
                    if(strict) { return false; }

                    // In non-strict mode '%' ist just accepted as suggested by
                    // https://url.spec.whatwg.org/#percent-decode
                    decoded[(*decoded_length)++] = string[i];
                }
                else
                {
                    char const decoded_char      = (char)((part_1 << 4) | part_2);
                    decoded[(*decoded_length)++] = decoded_char;
                    i += 2U; // Skip those two additional positions
                }
                break;
            }
            WC_FALLTHROUGH;
        default:
            decoded[(*decoded_length)++] = string[i];
        }
    }
    return true;
}

#ifndef __cplusplus

    /// Function (C variant) to determine maximum length
    /// of unencoded strings to be URL-encoded.
    ///
    /// \return
    ///   Maximum length of unencoded strings in bytes.
    //------------------------------------------------------------------------------
    static size_t wc_get_max_url_unencoded_length()
    {
        return WC_URL_UNENCODED_MAX;
    }

    /// Function (C variant) to determine maximum length
    /// of URL-encoded strings.
    ///
    /// \return
    ///   Maximum length of encoded strings in bytes.
    //------------------------------------------------------------------------------
    static size_t wc_get_max_url_encoded_length()
    {
        return WC_URL_ENCODED_MAX;
    }

#else

    /// Function (C++ variant: constexpr) to determine maximum length
    /// of unencoded strings to be URL-encoded.
    ///
    /// \return
    ///   Maximum length of unencoded strings in bytes.
    //------------------------------------------------------------------------------
    static inline constexpr size_t wc_get_max_url_unencoded_length()
    {
        return WC_URL_UNENCODED_MAX;
    }

    /// Function (C++ variant: constexpr) to determine maximum length
    /// of URL-encoded strings.
    ///
    /// \return
    ///   Maximum length of encoded strings in bytes.
    //------------------------------------------------------------------------------
    static inline constexpr size_t wc_get_max_url_encoded_length()
    {
        return WC_URL_ENCODED_MAX;
    }

    /// Encode (C++ variant) URL-safe the given string.
    ///
    /// \param data
    ///   The data string to be encoded.
    ///
    /// \throw std::runtime_error
    ///   Runtime exceptions are thrown if data can not be encoded
    ///   (e.g. data size too large).
    ///
    /// \return 
    ///   URL-encoded string representation of the data.
    ///
    /// \see wc_url_encode
    //------------------------------------------------------------------------------
    static inline std::string wc_url_encode(std::string const &data)
    {
        if(data.length() > wc_get_max_url_unencoded_length())
        {
            throw std::runtime_error("Data too large for URL encoding (may exceed the range of size_t)");
        }

        size_t const encoded_length_max = data.length() * 12U;
        std::string result(encoded_length_max, '\0');
        size_t actual_length = encoded_length_max;

        if(!wc_url_encode(data.c_str(), data.length(), &result[0], &actual_length))
        {
            throw std::runtime_error("Failed to URL encode data");
        }

        result.resize(actual_length);
        return result;
    }

    /// Decode (C++ variant) the given URL-encoded string.
    ///
    /// \param encoded
    ///   URL-encoded string to be decoded.
    ///
    /// \throw std::invalid_argument
    ///   Invalid argument exceptions are thrown if data can not be decoded and
    ///   strict mode is enabled (e.g. invalid hex character).
    ///
    /// \return 
    ///   Decoded string representation of the data.
    //------------------------------------------------------------------------------
    static inline std::string wc_url_decode(std::string const &encoded,
                                            bool               strict = false)
    {
        size_t const decoded_length_max = encoded.length();

        std::string result(decoded_length_max, '\0');
        size_t actual_length = decoded_length_max;

        if(!wc_url_decode(encoded.c_str(), encoded.length(), &result[0], &actual_length, strict))
        {
            throw std::invalid_argument("Failed to decode URL-encoded string");
        }

        result.resize(actual_length);
        return result;
    }

#endif // __cplusplus


#endif // INC_WC_URL_ENCODE_H_
//---- End of source file ------------------------------------------------------
