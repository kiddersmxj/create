#include <iostream>
#include <vector>
#include <ctime>

#include <std-k.hpp>

const std::string ProgramName = "create";
const time_t now = time(0);
inline const tm *ltm = localtime(&now);
const std::string Year = std::to_string(1900 + ltm->tm_year);
const std::string UsageNotes = R"(usage: create [ -h/-v ] [ -a/-c/-q ] [ -t language ]
              [ -n name ] [ -C/-S/-M ] [ -f ]
       create -c -t blank|cpp -n name [ -d dir ] [ --no-github ]
              [ --no-ccorral ] [ --colour colour ]
options:
    -h / --help         show help and usage notes
    -v / --version      print version and exit
    -t / --type         designate langage (pass '-t list' for list)
    -n / --name         name program/file
    -c / --create       create program and fs
    -a / --add          add file with respective header if required
    -m / --main         for c/cpp add a main & respective header
    -C / --class        for c/cpp add a class & respective header
    -S / --struct       for c/cpp add a struct header
    -q / --quickstart   for c/cpp start a project with install and main
    -f / --force        force even if files exist
    -d / --dir dir      with -c: make the project in dir instead of
                        $CREATE_BASE or ~/devel
    --no-github         with -c: skip creating kiddersmxj/<name> on GitHub
    --no-ccorral        with -c: do not write a .ccorral file
    --colour colour     with -c: ccorral colour (red green yellow blue
                        purple cyan orange pink, or none)
environment:
    CREATE_BASE         directory projects are created in (default ~/devel))";
const std::string Version = "1.0.0";
const std::vector<std::string> TypeList = { "blank", "cpp", "cmake", "license", "gdb", "gitignore", "readme", "bash", "sh", "python", "py" };
const std::string GitHubOwner = "kiddersmxj";
const std::string Author = "Maxamilian X J Kidd-May";
const std::vector<std::string> Colours = { "red", "green", "yellow", "blue", "purple", "cyan", "orange", "pink" };
const std::string Sh = R"( > /dev/null 2>&1)";

// Projects go in $CREATE_BASE if set, else ~/devel
inline std::string BasePath() {
    const char *Base = getenv("CREATE_BASE");
    if(Base && *Base) return std::string(Base) + "/";
    return HOME + "/devel/";
}
// Templates come from $CREATE_FILESTANDARDS if set (for testing a build
// before install), else the copy install.sh puts in ~/.cache
inline std::string FileStandardsPath() {
    const char *Path = getenv("CREATE_FILESTANDARDS");
    if(Path && *Path) return std::string(Path) + "/";
    return HOME + "/.cache/create/filestandards/";
}

// String to suround filestandard vars in
const std::string DelimString = "$#$";

const std::string LicenseFooterHash = "\n\n# Copyright (c) " + Year + ", " + Author + R"(
# All rights reserved.

# This source code is licensed under the MIT license found in the
# LICENSE file in the root directory of this source tree. )";

const std::string LicenseFooterSlash = "\n\n// Copyright (c) " + Year + ", " + Author + R"(
// All rights reserved.

// This source code is licensed under the MIT license found in the
// LICENSE file in the root directory of this source tree. )";

const std::string GDB = "b Breakpoint\n";

// MIT text after the copyright line
const std::string MitLicenseBody = R"(Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
)";

// .ccorral written into new projects; the colour line is filled in by create
const std::string CcorralHeader = R"(# ccorral: per-repo settings for this repo (not committed).
# Tag + Claude /color for sessions launched here. One of:
#   red green yellow blue purple cyan orange pink   (unset = no colour)
)";
const std::string CcorralFooter = R"(# How spoken announcements say this folder (default: its name).
#CCORRAL_SPOKEN_NAME="my project"
)";

const std::string GitIgnore = ".gdbinit\nbuild\n.ccorral\n";

const std::string Python = R"(#!/usr/bin/python

if __name__ == "__main__":
   main())";

// Copyright (c) 2023, Maxamilian Kidd-May
// All rights reserved.

// This source code is licensed under the MIT license found in the
// LICENSE file in the root directory of this source tree. )";
