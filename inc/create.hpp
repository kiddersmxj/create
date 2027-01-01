#ifndef Kcreate
#define Kcreate

#include "config.hpp"

#include <bits/getopt_core.h>
#include <unistd.h>
#include <iostream>
#include <getopt.h>
#include <std-k.hpp>
#include <sys/stat.h>
#include <fstream>
#include <sstream>
#include <filesystem>
#include <regex>
#include <algorithm>
#include <fcntl.h>
#include <sys/wait.h>

struct CreateOptions {
    std::string Name;
    std::string Type;
    bool GitHub = true;
    bool Ccorral = true;
    std::string Colour;
    std::string Dir;    // parent folder; empty means BasePath()
};

// false while BuildFS writes a new project: nothing to stage into yet
inline bool StageWithGit = true;

void Usage();
void Usage(std::string Message);
void PrintVersion();
void SetupDirinDir(std::string Name);
void BuildFS(std::string Name, bool Force);
void Add(std::string Name, std::string Type, std::string Additional, bool Force, int Quickstart);
bool Git(std::string Cmd);
bool Exists(const char *Name);
bool Exists(std::string Name);
void CreateFile(std::string Content, std::string Name, bool Force);
void CreateFile(std::string Content, std::string Path, std::string Name, bool Force);
std::string GetContent(std::string FileStandard, std::string Name);
std::string GetContent(std::string FileStandard);
void MakeExecutable(const std::string &Path);
void WriteFile(const std::string &Content, const std::string &Path);
int Run(const std::vector<std::string> &Args, const std::string &Dir, std::string &Output);
void MustRun(const std::vector<std::string> &Args, const std::string &Dir);
std::string CcorralContent(const std::string &Colour);
std::string MitLicense();
int CreateProject(const CreateOptions &O);
void CMakeAdd(const std::string& cmakeFilePath, const std::string& filePathToAdd);

#endif

// Copyright (c) 2023, Maxamilian Kidd-May
// All rights reserved.

// This source code is licensed under the MIT license found in the
// LICENSE file in the root directory of this source tree. )";
