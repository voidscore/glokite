#ifndef CLASSSEMANTICS_HPP
#define CLASSSEMANTICS_HPP

#define NonCopyable(ClassName) \
    ClassName(const ClassName &) = delete; \
    ClassName &operator=(const ClassName &) = delete;

#define NonMovable(ClassName) \
    ClassName(ClassName &&) = delete; \
    ClassName &operator=(ClassName &&) = delete;

#endif // CLASSSEMANTICS_HPP