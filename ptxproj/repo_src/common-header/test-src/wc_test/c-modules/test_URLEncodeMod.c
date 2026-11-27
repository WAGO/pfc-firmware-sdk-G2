//------------------------------------------------------------------------------
// Copyright (c) 2026 WAGO GmbH & Co. KG
//
//
// Permission is hereby granted, free of charge, to any person obtaining a copy
// of this software and associated documentation files (the "Software"), to deal
// in the Software without restriction, including without limitation the rights
// to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
// copies of the Software, and to permit persons to whom the Software is
// furnished to do so, subject to the following conditions:
//
//
// The above copyright notice and this permission notice shall be included in
// all copies or substantial portions of the Software.
//
//
// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
// IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
// FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT.  IN NO EVENT SHALL THE
// AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
// LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
// OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
// THE SOFTWARE.
//------------------------------------------------------------------------------
//------------------------------------------------------------------------------
///  \file
///
///  \brief    Test module for URL encoding header (C).
///
///  \author   PEn: WAGO GmbH & Co. KG
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// include files
//------------------------------------------------------------------------------
#include "test_URLEncodeMod.h"
#include "wc/url_encode.h"

#include <stdlib.h>

//------------------------------------------------------------------------------
// defines; structure, enumeration and type definitions
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// function prototypes
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// macros
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// variables' and constants' definitions
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// function implementation
//------------------------------------------------------------------------------
bool test_url_endecode_c(char   const *string,
                         size_t        string_length,
                         char         *decoded,
                         size_t       *decoded_length,
                         bool          strict)
{
  size_t const needed_bytes   = string_length * 3U;

  char        *encoded_bytes  = (char *)malloc(needed_bytes);
  size_t       encoded_length = 0;

  bool success = needed_bytes < wc_get_max_url_encoded_length();
  if(success)
  {
    success = wc_url_encode(string, string_length, encoded_bytes, &encoded_length);
  }

  if(success)
  {
    success = string_length < wc_get_max_url_unencoded_length();
  }

  if(success)
  {
    success = wc_url_decode(encoded_bytes, encoded_length, decoded, decoded_length, strict);
  }
  free(encoded_bytes);

  return success;
}


//---- End of source file ------------------------------------------------------
