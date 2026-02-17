#pragma once

#include <ctermios>
#include <cunistd>
#include <iostream>
#include <map>
#include <string>
#include <vector>

using namespace std;
using idx_t = size_t;
using timestamp_t = size_t;

class RawMode {
    termios original;

protected:
    RawMode() {
        tcgetattr(STDIN_FILENO, &original);

        termios raw = original;
        raw.c_lflag &= ~(ICANON | ECHO);   // disable canonical mode + echo
        raw.c_cc[VMIN] = 1;                // read returns after 1 byte
        raw.c_cc[VTIME] = 0;

        tcsetattr(STDIN_FILENO, TCSANOW, &raw);
    }

    ~RawMode() {
        tcsetattr(STDIN_FILENO, TCSANOW, &original);
    }
};

struct Shell {
    string name;
    queue<string> inbox, outbox;

    struct CommandBlock {
        Shell& shell;
        string input, output;
        //timestamp_t start, end;
    };
    vector<CommandBlock> history;

    Shell(string name): name(name) {}

    auto operator<<(const string& cmd) -> Shell& {
        input.push(cmd);
        return *this;
    }
        
    auto operator>>(string& s) -> Shell& {
        s = output.pop();
        return *this;
    }

protected:
    virtual auto eval(string) -> optional<string> = 0;

public:
    auto operator()(this auto&& self) -> void {
        output.push(self(input.pop()));
    }

    auto operator()(this auto&& self, string s) -> optional<string> {
        self << s;
        self();
        self >> s;
        return s;
    }

    virtual auto prompt() const noexcept -> string = 0;

    auto operator()(const Shell& lhs, const Shell& rhs) {
        return lhs.name < rhs.name;
    }
};

struct Orc: private RawMode, public Shell {
    set<Shell> shells;
    vector<Shell>::iterator active;

    Orc(string name = "orc"): Shell(name) {
        active = shells.
    }

    virtual auto eval(string cmd) override -> optional<string> {
        if (active == shells.end())
            return null_opt;
        return (*active)(cmd);
    }

    virtual auto prompt() const noexcept override -> string {
        return "> ";
    }

    auto operator<<(Shell shell) -> Orc& {
        shells.insert(std::move(shell));
    }
};

struct Zsh: public Shell {
    Zsh(string name = "zsh", vector<Shell> shells = {}):
        Shell(name) {}

    virtual auto eval(string cmd) override -> optional<string> {
        // TODO: Implement
    }
};
