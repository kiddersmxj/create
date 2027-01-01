#include "../inc/create.hpp"
namespace fs = std::filesystem;

int main(int argc, char** argv) {
    int HelpFlag = 0;
    int VersionFlag = 0;
    int CreateFlag = 0;
    int AddFlag = 0;
    int ForceFlag = 0;
    int TestFlag = 0;
    bool Force = 0;
    int QuickstartFlag = 0;
    int AdditionalFlag = 0;
    int NoGitHubFlag = 0;
    int NoCcorralFlag = 0;
    std::string Colour = "";
    std::string Dir = "";
    std::string Additional = "";
    std::string Type = "";
    std::string Name = "";
    int opt;

    // Get opt option defenitions
    struct option Opts[] = {
        { "help", no_argument, &HelpFlag, 1 },
        { "version", no_argument, &VersionFlag, 1 },
        { "create", no_argument, &CreateFlag, 1 },
        { "add", no_argument, &AddFlag, 1 },
        { "force", no_argument, &ForceFlag, 1 },
        { "main", no_argument, &AdditionalFlag, 1 },
        { "class", no_argument, &AdditionalFlag, 1 },
        { "struct", no_argument, &AdditionalFlag, 1 },
        { "type", required_argument, NULL, 't' },
        { "name", required_argument, NULL, 'n' },
        { "test", no_argument, &TestFlag, 1 },
        { "quickstart", no_argument, &QuickstartFlag, 1 },
        { "no-github", no_argument, &NoGitHubFlag, 1 },
        { "no-ccorral", no_argument, &NoCcorralFlag, 1 },
        { "colour", required_argument, NULL, 'o' },
        { "dir", required_argument, NULL, 'd' },
        { 0 }
    };

    // Infinite loop, to be broken when we are done parsing options
    while (1) {
        opt = getopt_long(argc, argv, "qhvcafmCSt:n:d:", Opts, 0);

        // A return value of -1 indicates that there are no more options
        if (opt == -1) {
            if(HelpFlag && VersionFlag) {
                Usage();;
                return EXIT_FAILURE;
            } else if(CreateFlag) {
                if(Additional == "main") {
                    Usage("Main will be created with filesystem. Ommitting -m");
                } else if(Additional != "") {
                    Usage("Additonal files can be added post-creation of fs. Omitting");
                }
            } else if(AdditionalFlag > 1) {
                Usage("Only one additonal (eg. -C, -S...) can be used at a time");
                return EXIT_FAILURE;
            }
            break;
        } 

        switch (opt) {
        case 'h':
            HelpFlag = 1;
            break;
        case 'v':
            VersionFlag = 1;
            break;
        case 't':
            Type = optarg;
            break;
        case 'n':
            Name = optarg;
            break;
        case 'c':
            CreateFlag = 1;
            break;
        case 'a':
            AddFlag = 1;
            break;
        case 'f':
            ForceFlag = 1;
            Force = 1;
            break;
        case 'M':
            AdditionalFlag++;
            Additional = "main";
            break;
        case 'C':
            AdditionalFlag++;
            Additional = "class";
            break;
        case 'S':
            AdditionalFlag++;
            Additional = "struct";
            break;
        case 'q':
            QuickstartFlag = 1;
            break;
        case 'o':
            Colour = optarg;
            break;
        case 'd':
            Dir = optarg;
            break;
        case 0:
            // long option that only sets a flag
            break;
        case '?':
            Usage();
            return EXIT_FAILURE;
        default:
            Usage();
            break;
        }
    }

    // Act on flags
    if(HelpFlag) {
        Usage();
        return EXIT_SUCCESS;
    }
    if(VersionFlag) {
        PrintVersion();
        return EXIT_SUCCESS;
    }
    if(ForceFlag) Force = 1;
    if(Type == "list") {
        /* std::cout << "Current suported types:" << std::endl; */
        for(std::string s: TypeList)
            std::cout << s << std::endl;
        return EXIT_SUCCESS;
    }

    if(CreateFlag) {
        CreateOptions O;
        O.Name = Name;
        O.Type = Type;
        O.GitHub = !NoGitHubFlag;
        O.Ccorral = !NoCcorralFlag;
        O.Colour = Colour;
        O.Dir = Dir;
        return CreateProject(O);
    }

    if(AddFlag) {
        try { Add(Name, Type, Additional, Force, QuickstartFlag); }
        catch(std::string Message) {
            Usage(Message);
            return EXIT_FAILURE;
        }
        catch(const char *Message) {
            Usage(Message);
            return EXIT_FAILURE;
        }
        catch(const std::exception &E) {
            Usage(E.what());
            return EXIT_FAILURE;
        }
        return EXIT_SUCCESS;
    }

    if(QuickstartFlag) {
        try { 
            SetupDirinDir(Name);
            Add(Name, "cpp", "main", Force, QuickstartFlag);
            Add(Name, "sh", "install", Force, QuickstartFlag);
        }
        catch(std::string Message) {
            Usage(Message);
            return EXIT_FAILURE;
        }
        catch(const char *Message) {
            Usage(Message);
            return EXIT_FAILURE;
        }
        catch(const std::exception &E) {
            Usage(E.what());
            return EXIT_FAILURE;
        }
        return EXIT_SUCCESS;
    }

    if(TestFlag) {
        GetContent("CMakeLists.txt", "ajj");
        GetContent("LICENSE");
        GetContent("install.sh");
        return EXIT_SUCCESS;
    }

    Usage();
    return EXIT_FAILURE;
}

void Usage() {
    std::cout << UsageNotes << std::endl;
}

void Usage(std::string Message) {
    std::cout << Message << std::endl;
    std::cout << UsageNotes << std::endl;
}

void PrintVersion() {
    std::cout << ProgramName << ": version " << Version << std::endl;
}

void SetupDirinDir(std::string Name) {
    const std::string Path = Name;
    k::MkDir(Path);
    chdir(Path.c_str());
}

// Writes the C++/CMake skeleton into the current directory. Nothing is
// staged here: the repo does not exist yet, and a stray `git add` would land
// in whatever repo encloses the base dir.
void BuildFS(std::string Name, bool Force) {
    StageWithGit = false;
    Add(Name, "cpp", "main", Force, 0);
    Add("config", "cpp", "", Force, 0);
    Add(Name, "cmake", "", Force, 0);
    Add(Name, "readme", "", Force, 0);
    Add("", "gdb", "", Force, 0);
    Add("", "gitignore", "", Force, 0);
    Add("", "license", "", Force, 0);
    StageWithGit = true;
}

void Add(std::string Name, std::string Type, std::string Additional, bool Force, int Quickstart) {
    if(Type == "cpp") {
        if(Name == "config") { // config file
            CreateFile(GetContent("config.hpp", Name), "inc/" , Name + ".hpp", Force);
            Git("add inc/config.hpp");
            CreateFile(GetContent("config.cpp", Name), "src/" , Name + ".cpp", Force);
            Git("add src/config.cpp");
            CreateFile(GetContent("config.conf", Name), "." , Name + ".conf", Force);
            Git("add config.conf");
        } else {
            if(Name == "") throw "Passing a name is required for this operation";
            if(Additional == "main") { // TODO add classes/stucts
                if(Quickstart) {
                    CreateFile("#include <iostream>\n\nint main(int argc, char** argv) {\n}" + LicenseFooterSlash, "./", Name + ".cpp", Force);
                } else {
                    CreateFile(GetContent("main.cpp", Name), "src/", Name + ".cpp", Force);
                    CreateFile(GetContent("main.hpp", Name), "inc/", Name + ".hpp", Force);
                }
            } else if(Additional == "class") {
                CreateFile(GetContent("class.cpp", Name), "src/", Name + ".cpp", Force);
                CreateFile(GetContent("class.hpp", Name), "inc/", Name + ".hpp", Force);
            } else if(Additional == "struct") {
                std::string name = Name;
                name[0] = toupper(name[0]);
                CreateFile("#ifndef K" + Name + Name + "\n#define K" + Name + Name \
                                    + "\n\n#include \"config.hpp\"" \
                                    + "\n\ntypedef struct {\n} " + name + ";" \
                                    + "\n\n#endif" + LicenseFooterSlash, "inc/", \
                                    Name + ".hpp", Force);
            } else {
                CreateFile(GetContent("source.cpp", Name), "src/", Name + ".cpp", Force);
                CreateFile(GetContent("header.hpp", Name), "inc/", Name + ".hpp", Force);
                CMakeAdd("./CMakeLists.txt", "src/" + Name + ".cpp");
            }
            Git("add src/" + Name + ".cpp");
            Git("add inc/" + Name + ".hpp");
        }
    } else if(Type == "cmake") {
        if(Name == "") throw "Passing a name is required for this operation";
        CreateFile(GetContent("CMakeLists.txt", Name), "CMakeLists.txt", Force);
        CreateFile(GetContent("install.sh"), "install.sh", Force);
        MakeExecutable("install.sh");
        CreateFile(GetContent("cmake.yml"), ".github/workflows/", "cmake.yml", Force);
        Git("add CMakeLists.txt");
        Git("add .github");
        Git("add install.sh");
    } else if(Type == "license") {
        CreateFile(GetContent("LICENSE"), "LICENSE", Force);
        Git("add LICENSE");
    } else if(Type == "gdb") {
        CreateFile(GDB, ".gdbinit", Force);
        Git("add .gdbinit");
    } else if(Type == "gitignore") {
        CreateFile(GitIgnore, ".gitignore", Force);
        Git("add .gitignore");
    } else if(Type == "readme") {
        CreateFile(GetContent("README.md", Name), "README.md", Force);
        Git("add README.md");
    } else if(Type == "bash" || Type == "sh") {
        if(Name == "") throw "Passing a name is required for this operation";
        if (Additional == "install") {
            CreateFile("#!/bin/bash\n\ng++ " + Name + ".cpp -o " + Name, "install.sh", Force);
            MakeExecutable("install.sh");
        } else {
            CreateFile("#!/bin/bash\n", Name + ".sh", Force);
            MakeExecutable(Name + ".sh");
            Git("add " + Name + ".sh");
        }
    } else if(Type == "python" || Type == "py") {
        if(Name == "") throw "Passing a name is required for this operation";
        CreateFile(Python, Name + ".py", Force);
        Git("add " + Name + ".py");
    } else
        throw "Passing a type is required for this operation";
    return;
}

bool Git(std::string Cmd) {
    if(!StageWithGit) return 0;
    Cmd =  "git " + Cmd + Sh;
    std::string Output;
    int result = k::ExecCmd(Cmd, Output);
    /* std::cout << "0: " << Output << std::endl; */
    return result;
}

bool Exists(const char *Name) {
    /* std::ifstream f(Name); */
    /* return f.good(); */
    struct stat buffer;
    if(stat(Name, &buffer) == 0) return 1;
    return 0;
}

bool Exists(std::string Name) {
    struct stat buffer;
    if(stat(Name.c_str(), &buffer) == 0) return 1;
    return 0;
}

void CreateFile(std::string Content, std::string Name, bool Force) {
    if(!Force)
        if(Exists(Name)) throw "A '" + Name + "' file exists! If you are sure you want to do this use -f / --force.";
    WriteFile(Content, Name);
}

void CreateFile(std::string Content, std::string Path, std::string Name, bool Force) {
    if(!Force)
        if(Exists(Path + Name)) throw "A '" + Path + Name + "' file exists! If you are sure you want to do this use -f / --force.";
    std::string Seg;
    std::stringstream P(Path);
    std::vector<std::string> IncrementingPath;
    while(std::getline(P, Seg, '/')) {
        if(Seg == Name) break;
        IncrementingPath.push_back(Seg);
    }
    std::string path = "";
    for(std::string p: IncrementingPath) {
        if(path != "") path = path + "/" + p;
        else path = p;
        k::MkDir(path);
    }
    WriteFile(Content, Path + "/" + Name);
}

std::string GetContent(std::string FileStandard, std::string Name) {
    std::string Content;
    std::string ProjectName = fs::current_path().filename();

    std::string Line;
    std::ifstream FileToRead(FileStandardsPath() + FileStandard);
    if(!FileToRead.is_open())
        throw "Missing file standard " + FileStandardsPath() + FileStandard + " (run install.sh)";
    while(getline(FileToRead, Line)) {
        std::string L = Line;
        std::vector<std::string> Words;
        k::SplitString(L, DelimString, Words, 0);
        std::string LineOut;
        for(std::string &Word: Words) {
            if(Word == "Name") {
                Word = Name;
                Word[0] = toupper(Name[0]);
            } else if(Word == "NAME") {
                // used in header guards, so anything not alphanumeric becomes _
                Word = Name;
                for(int i(0); i<Word.size(); i++)
                    Word[i] = isalnum((unsigned char)Word[i]) ? toupper(Word[i]) : '_';
            } else if(Word == "name")
                Word = Name;
            else if(Word == "programname")
                Word = ProjectName;
            else if(Word == "PROGRAMNAME") {
                Word = ProjectName;
                for(int i(0); i<Word.size(); i++)
                    Word[i] = isalnum((unsigned char)Word[i]) ? toupper(Word[i]) : '_';
            } else if(Word == "year")
                Word = Year;
            LineOut = LineOut + Word;
        }
        Content = Content + LineOut + "\n";
    }

    FileToRead.close();
    return Content;
}

std::string GetContent(std::string FileStandard) {
    std::string Content;

    std::string Line;
    std::ifstream FileToRead(FileStandardsPath() + FileStandard);
    if(!FileToRead.is_open())
        throw "Missing file standard " + FileStandardsPath() + FileStandard + " (run install.sh)";
    while(getline(FileToRead, Line)) {
        std::string L = Line;
        std::vector<std::string> Words;
        k::SplitString(L, DelimString, Words, 0);
        std::string LineOut;
        for(std::string &Word: Words) {
            if(Word == "year")
                Word = Year;
            LineOut = LineOut + Word;
        }
        Content = Content + LineOut + "\n";
    }

    FileToRead.close();
    return Content;
}

void MakeExecutable(const std::string &Path) {
    std::error_code Ec;
    fs::permissions(Path, fs::perms::owner_exec | fs::perms::group_exec | fs::perms::others_exec,
                    fs::perm_options::add, Ec);
    if(Ec) throw "Could not make " + Path + " executable: " + Ec.message();
}

void WriteFile(const std::string &Content, const std::string &Path) {
    std::ofstream Out(Path);
    if(!Out.is_open()) throw "Could not open " + Path + " for writing";
    Out << Content;
    Out.close();
    if(Out.fail()) throw "Could not write " + Path;
}

// Runs a command without a shell, in Dir, with stdin from /dev/null.
// stdout and stderr are captured together in Output. Returns the exit
// status, or -1 if the command could not be started or was killed.
int Run(const std::vector<std::string> &Args, const std::string &Dir, std::string &Output) {
    Output.clear();
    int Pipe[2];
    if(pipe(Pipe) != 0) return -1;
    pid_t Pid = fork();
    if(Pid < 0) {
        close(Pipe[0]);
        close(Pipe[1]);
        return -1;
    }
    if(Pid == 0) {
        int DevNull = open("/dev/null", O_RDONLY);
        if(DevNull >= 0) dup2(DevNull, 0);
        dup2(Pipe[1], 1);
        dup2(Pipe[1], 2);
        close(Pipe[0]);
        close(Pipe[1]);
        if(!Dir.empty() && chdir(Dir.c_str()) != 0) {
            perror(("chdir " + Dir).c_str());
            _exit(127);
        }
        // never wait on a prompt: this may run from a service with no terminal
        setenv("GIT_TERMINAL_PROMPT", "0", 1);
        setenv("GH_PROMPT_DISABLED", "1", 1);
        std::vector<char *> Argv;
        for(const std::string &A: Args) Argv.push_back(const_cast<char *>(A.c_str()));
        Argv.push_back(nullptr);
        execvp(Argv[0], Argv.data());
        perror(("exec " + Args[0]).c_str());
        _exit(127);
    }
    close(Pipe[1]);
    char Buf[4096];
    ssize_t N;
    while((N = read(Pipe[0], Buf, sizeof Buf)) > 0 || (N < 0 && errno == EINTR))
        if(N > 0) Output.append(Buf, N);
    close(Pipe[0]);
    int Status;
    while(waitpid(Pid, &Status, 0) < 0)
        if(errno != EINTR) return -1;
    if(WIFEXITED(Status)) return WEXITSTATUS(Status);
    return -1;
}

// Last non-empty line of a command's output, for one-line error messages
static std::string LastLine(const std::string &Output) {
    std::string Line, Last;
    std::stringstream S(Output);
    while(std::getline(S, Line))
        if(Line.find_first_not_of(" \t\r") != std::string::npos) Last = Line;
    return Last;
}

// Runs a command and throws a one-line error if it fails
void MustRun(const std::vector<std::string> &Args, const std::string &Dir) {
    std::string Output;
    int Result = Run(Args, Dir, Output);
    if(Result != 0) {
        std::string Cmd;
        for(const std::string &A: Args) Cmd += (Cmd.empty() ? "" : " ") + A;
        std::string Detail = LastLine(Output);
        throw "'" + Cmd + "' failed (exit " + std::to_string(Result) + ")"
            + (Detail.empty() ? "" : ": " + Detail);
    }
}

std::string CcorralContent(const std::string &Colour) {
    std::string ColourLine = (Colour.empty() || Colour == "none")
        ? "#CCORRAL_COLOR=cyan\n" : "CCORRAL_COLOR=" + Colour + "\n";
    return CcorralHeader + ColourLine + CcorralFooter;
}

std::string MitLicense() {
    return "MIT License\n\nCopyright (c) " + Year + " " + Author + "\n\n" + MitLicenseBody;
}

static void Fail(const std::string &Message) {
    std::cerr << ProgramName << ": " << Message << std::endl;
}

// create -c: validate everything, refuse before touching anything, then
// build the project, commit, and optionally push to a new private GitHub repo.
// On success the absolute project path is the last line on stdout.
int CreateProject(const CreateOptions &O) {
    if(O.Type != "blank" && O.Type != "cpp") {
        Fail(O.Type.empty() ? "-c needs a type: -t blank or -t cpp"
                            : "-c does not support type '" + O.Type + "' (use blank or cpp)");
        return EXIT_FAILURE;
    }
    static const std::regex NameRe("^[A-Za-z0-9][A-Za-z0-9._-]*$");
    if(!std::regex_match(O.Name, NameRe)) {
        Fail("invalid name '" + O.Name + "': must match ^[A-Za-z0-9][A-Za-z0-9._-]*$");
        return EXIT_FAILURE;
    }
    if(!O.Colour.empty() && O.Colour != "none"
            && std::find(Colours.begin(), Colours.end(), O.Colour) == Colours.end()) {
        Fail("invalid colour '" + O.Colour + "': use red green yellow blue purple cyan orange pink or none");
        return EXIT_FAILURE;
    }

    const std::string Base = O.Dir.empty() ? BasePath() : O.Dir + "/";
    const std::string Path = fs::absolute(fs::path(Base) / O.Name).lexically_normal().string();
    std::error_code Ec;
    if(fs::exists(fs::symlink_status(Path, Ec)) ) {
        Fail(Path + " already exists");
        return EXIT_FAILURE;
    }
    const std::string Repo = GitHubOwner + "/" + O.Name;
    if(O.GitHub) {
        std::string Output;
        int Result = Run({ "gh", "repo", "view", Repo, "--json", "name" }, "", Output);
        if(Result == 0) {
            Fail("GitHub repo " + Repo + " already exists");
            return EXIT_FAILURE;
        }
        if(Output.find("Could not resolve to a Repository") == std::string::npos) {
            std::string Detail = LastLine(Output);
            Fail("could not check GitHub for " + Repo + " (gh exit " + std::to_string(Result) + ")"
                 + (Detail.empty() ? "" : ": " + Detail));
            return EXIT_FAILURE;
        }
    }

    // Past this point the directory is ours. If anything fails before
    // GitHub is touched, remove it so a retry starts clean.
    bool GitHubTouched = false;
    try {
        fs::create_directories(Base, Ec);
        if(Ec) throw "could not create base dir " + Base + ": " + Ec.message();
        if(!fs::create_directory(Path, Ec) || Ec)
            throw "could not create " + Path + (Ec ? ": " + Ec.message() : "");
        if(chdir(Path.c_str()) != 0) throw "could not enter " + Path;

        if(O.Type == "blank") {
            WriteFile("# " + O.Name + "\n", "README.md");
            WriteFile(".ccorral\n", ".gitignore");
            WriteFile(MitLicense(), "LICENSE");
        } else {
            BuildFS(O.Name, false);
        }
        if(O.Ccorral) WriteFile(CcorralContent(O.Colour), ".ccorral");

        MustRun({ "git", "init", "-q", "-b", "main" }, Path);
        MustRun({ "git", "add", "-A" }, Path);
        MustRun({ "git", "commit", "-q", "-m", "Initial commit" }, Path);

        if(O.GitHub) {
            GitHubTouched = true;
            MustRun({ "gh", "repo", "create", Repo, "--private", "--source", ".",
                      "--remote", "origin", "--push" }, Path);
        }
    } catch(...) {
        std::string Message;
        try { throw; }
        catch(const std::string &M) { Message = M; }
        catch(const char *M) { Message = M; }
        catch(const std::exception &E) { Message = E.what(); }
        if(!GitHubTouched) {
            chdir("/");
            fs::remove_all(Path, Ec);
            Fail(Message + " (removed " + Path + ")");
        } else {
            Fail(Message + " (local project left at " + Path + ")");
        }
        return EXIT_FAILURE;
    }

    std::cout << Path << std::endl;
    return EXIT_SUCCESS;
}

void CMakeAdd(const std::string& cmakeFilePath, const std::string& filePathToAdd) {
    // Read the existing CMakeLists.txt content
    std::ifstream cmakeFileIn(cmakeFilePath);
    if (!cmakeFileIn.is_open()) {
        throw std::runtime_error("Unable to open CMakeLists.txt file.");
    }

    std::ostringstream fileContents;
    fileContents << cmakeFileIn.rdbuf();
    cmakeFileIn.close();

    std::string content = fileContents.str();

    // Find the last occurrence of "target_sources"
    size_t pos = content.rfind("target_sources");
    if (pos == std::string::npos) {
        throw std::runtime_error("target_sources section not found in CMakeLists.txt.");
    }

    // Find the closing parenthesis of the last target_sources block
    size_t endPos = content.find(')', pos);
    if (endPos == std::string::npos) {
        throw std::runtime_error("Closing parenthesis for target_sources not found.");
    }

    // Insert the new file path with PRIVATE just before the closing parenthesis
    std::string insertion = "    PRIVATE " + filePathToAdd + "\n";
    content.insert(endPos, insertion);

    // Write the modified content back to the file
    std::ofstream cmakeFileOut(cmakeFilePath);
    if (!cmakeFileOut.is_open()) {
        throw std::runtime_error("Unable to write to CMakeLists.txt file.");
    }

    cmakeFileOut << content;
    cmakeFileOut.close();
}


// Copyright (c) 2023, Maxamilian Kidd-May
// All rights reserved.

// This source code is licensed under the MIT license found in the
// LICENSE file in the root directory of this source tree. )";
