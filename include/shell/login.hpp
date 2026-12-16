#pragma once

namespace shell {

class Login {
public:
    bool draw(bool swiping);

private:
    char username[64]{};
    char password[128]{};
    bool reveal = false;
};

}
