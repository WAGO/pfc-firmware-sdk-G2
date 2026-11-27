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
///  \brief    Test for log MACRO in release configuration.
///
///  \author   PEn: WAGO GmbH & Co. KG
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// include files
//------------------------------------------------------------------------------

#ifndef NDEBUG
#define NDEBUG
#define RESET_NDEBUG
#endif

#include "wc/log.h"

#include <string>
#include <gtest/gtest.h>

using std::string;
using std::to_string;

//------------------------------------------------------------------------------
// test implementation
//------------------------------------------------------------------------------
class Log_Fixture;

std::string test_function_for_debug_macro(bool &called,
                                          char const *message)
{
  called = true;
  return message;
}

TEST(Log_Macro, DebugMacroArgumentEvaluation)
{
  bool       call      = false;
  char const message[] = "Debugging";

  WC_DEBUG_LOG(test_function_for_debug_macro(call, message));

  EXPECT_FALSE(call);
}

#ifdef RESET_NDEBUG
#undef NDEBUG
#undef RESET_NDEBUG
#endif


//---- End of source file ------------------------------------------------------
