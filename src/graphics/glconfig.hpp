#ifndef GLCONFIG_HPP
#define GLCONFIG_HPP

namespace gl {

struct Config {
    int major = 3;
    int minor = 3;
    bool debugContext = false;
};

}

#endif // GLCONFIG_HPP