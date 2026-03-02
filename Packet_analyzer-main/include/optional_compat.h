#ifndef OPTIONAL_COMPAT_H
#define OPTIONAL_COMPAT_H

// Compatibility header for std::optional in older C++ compilers
// For GCC < 9.0, we use std::experimental::optional if available
// Otherwise, provide a minimal implementation for use with T*

#if __cplusplus >= 201703L
    #include <optional>
    // C++17 has std::optional
#else
    // For older compilers, try experimental optional
    #if __has_include(<experimental/optional>)
        #include <experimental/optional>
        namespace std {
            template<typename T>
            using optional = std::experimental::optional<T>;
            using nullopt_t = std::experimental::nullopt_t;
            constexpr auto nullopt = std::experimental::nullopt;
        }
    #else
        // Minimal fallback implementation
        namespace std {
            struct nullopt_t {};
            constexpr nullopt_t nullopt;

            template<typename T>
            class optional {
            private:
                bool has_value_;
                T value_;

            public:
                optional() : has_value_(false) {}
                optional(nullopt_t) : has_value_(false) {}
                optional(const T& value) : has_value_(true), value_(value) {}
                optional(T&& value) : has_value_(true), value_(std::move(value)) {}

                T& operator*() { return value_; }
                const T& operator*() const { return value_; }
                T* operator->() { return &value_; }
                const T* operator->() const { return &value_; }

                explicit operator bool() const { return has_value_; }
                bool has_value() const { return has_value_; }

                T& value() {
                    if (!has_value_) throw std::runtime_error("bad optional access");
                    return value_;
                }

                const T& value() const {
                    if (!has_value_) throw std::runtime_error("bad optional access");
                    return value_;
                }

                template<typename U>
                T value_or(U&& default_value) const {
                    return has_value_ ? value_ : static_cast<T>(default_value);
                }
            };
        }
    #endif
#endif

#endif // OPTIONAL_COMPAT_H
