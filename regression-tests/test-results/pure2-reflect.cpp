
#define CPP2_INCLUDE_STD         Yes

//=== Cpp2 type declarations ====================================================


#include "cpp2util.h"

#line 1 "pure2-reflect.cpp2"
class point;
#line 2 "pure2-reflect.cpp2"

#line 8 "pure2-reflect.cpp2"
class size;

#line 14 "pure2-reflect.cpp2"
class nothing;

#line 19 "pure2-reflect.cpp2"
class color;

template<typename T> class box;

#line 27 "pure2-reflect.cpp2"
class permission;


//=== Cpp2 type definitions and function declarations ===========================

#line 1 "pure2-reflect.cpp2"
class point
#line 2 "pure2-reflect.cpp2"
 {
    private: int x {1}; 
    private: std::string name {"origin"}; 
    public: explicit point();
    public: [[nodiscard]] constexpr static auto _cpp2_reflect_name() -> std::string_view;
public: [[nodiscard]] constexpr static auto _cpp2_reflect_field_names() -> std::array<std::string_view,2>;
public: static auto _cpp2_reflect_fields(auto& self, auto& visit) -> void;

    public: point(point const&) = delete; /* No 'that' constructor, suppress copy */
    public: auto operator=(point const&) -> void = delete;

#line 6 "pure2-reflect.cpp2"
};

class size
 {
    public: int width {2}; 
    public: int height {3}; 
    public: size(auto&& width_, auto&& height_)
CPP2_REQUIRES_ (std::is_convertible_v<CPP2_TYPEOF(width_), std::add_const_t<int>&> && std::is_convertible_v<CPP2_TYPEOF(height_), std::add_const_t<int>&>) ;
public: size();
public: [[nodiscard]] constexpr static auto _cpp2_reflect_name() -> std::string_view;
public: [[nodiscard]] constexpr static auto _cpp2_reflect_field_names() -> std::array<std::string_view,2>;
public: static auto _cpp2_reflect_fields(auto& self, auto& visit) -> void;

#line 12 "pure2-reflect.cpp2"
};

class nothing
 {
    public: explicit nothing();
    public: [[nodiscard]] constexpr static auto _cpp2_reflect_name() -> std::string_view;
public: [[nodiscard]] constexpr static auto _cpp2_reflect_field_names() -> std::array<std::string_view,0>;
public: static auto _cpp2_reflect_fields(auto& self, auto& visit) -> void;

    public: nothing(nothing const&) = delete; /* No 'that' constructor, suppress copy */
    public: auto operator=(nothing const&) -> void = delete;

#line 17 "pure2-reflect.cpp2"
};

class color {
private: cpp2::i8 _value; private: constexpr color(cpp2::impl::in<cpp2::i64> _val);

private: constexpr auto operator=(cpp2::impl::in<cpp2::i64> _val) -> color& ;
public: static const color red;
public: static const color green;
public: static const color blue;
public: [[nodiscard]] constexpr auto get_raw_value() const& -> cpp2::i8;
public: constexpr explicit color();
public: constexpr color(color const& that);
public: constexpr auto operator=(color const& that) -> color& ;
public: constexpr color(color&& that) noexcept;
public: constexpr auto operator=(color&& that) noexcept -> color& ;
public: [[nodiscard]] auto operator<=>(color const& that) const& -> std::strong_ordering = default;
public: [[nodiscard]] auto to_string_impl(cpp2::impl::in<std::string_view> prefix) const& -> std::string;
public: [[nodiscard]] auto to_string() const& -> std::string;
public: [[nodiscard]] auto to_code() const& -> std::string;
public: [[nodiscard]] static auto from_string(cpp2::impl::in<std::string_view> s) -> color;
public: [[nodiscard]] static auto from_code(cpp2::impl::in<std::string_view> s) -> color;
public: [[nodiscard]] constexpr static auto _cpp2_reflect_name() -> std::string_view;
public: [[nodiscard]] constexpr static auto _cpp2_reflect_enumerators() -> std::array<cpp2::refl::enumerator<color>,3>;

#line 19 "pure2-reflect.cpp2"
};

template<typename T> class box
 {
    private: T content {}; 
    public: explicit box();
    public: [[nodiscard]] constexpr static auto _cpp2_reflect_name() -> std::string_view;
public: [[nodiscard]] constexpr static auto _cpp2_reflect_field_names() -> std::array<std::string_view,1>;
public: static auto _cpp2_reflect_fields(auto& self, auto& visit) -> void;

    public: box(box const&) = delete; /* No 'that' constructor, suppress copy */
    public: auto operator=(box const&) -> void = delete;

#line 25 "pure2-reflect.cpp2"
};

class permission {
private: cpp2::u8 _value; private: constexpr permission(cpp2::impl::in<cpp2::i64> _val);

private: constexpr auto operator=(cpp2::impl::in<cpp2::i64> _val) -> permission& ;
public: constexpr auto operator|=(permission const& that) & -> decltype(auto);
public: constexpr auto operator&=(permission const& that) & -> decltype(auto);
public: constexpr auto operator^=(permission const& that) & -> decltype(auto);
public: [[nodiscard]] constexpr auto operator|(permission const& that) const& -> permission;
public: [[nodiscard]] constexpr auto operator&(permission const& that) const& -> permission;
public: [[nodiscard]] constexpr auto operator^(permission const& that) const& -> permission;
public: [[nodiscard]] constexpr auto has(permission const& that) const& -> bool;
public: constexpr auto set(permission const& that) & -> void;
public: constexpr auto clear(permission const& that) & -> void;
public: static const permission read;
public: static const permission write;
public: static const permission none;
public: [[nodiscard]] constexpr auto get_raw_value() const& -> cpp2::u8;
public: constexpr explicit permission();
public: constexpr permission(permission const& that);
public: constexpr auto operator=(permission const& that) -> permission& ;
public: constexpr permission(permission&& that) noexcept;
public: constexpr auto operator=(permission&& that) noexcept -> permission& ;
public: [[nodiscard]] auto operator<=>(permission const& that) const& -> std::strong_ordering = default;
public: [[nodiscard]] auto to_string_impl(cpp2::impl::in<std::string_view> prefix, cpp2::impl::in<std::string_view> separator) const& -> std::string;
public: [[nodiscard]] auto to_string() const& -> std::string;
public: [[nodiscard]] auto to_code() const& -> std::string;
public: [[nodiscard]] static auto from_string(cpp2::impl::in<std::string_view> s) -> permission;
public: [[nodiscard]] static auto from_code(cpp2::impl::in<std::string_view> s) -> permission;
public: [[nodiscard]] constexpr static auto _cpp2_reflect_name() -> std::string_view;
public: [[nodiscard]] constexpr static auto _cpp2_reflect_enumerators() -> std::array<cpp2::refl::enumerator<permission>,3>;

#line 27 "pure2-reflect.cpp2"
};

template<typename T> auto show_type() -> void;

#line 38 "pure2-reflect.cpp2"
auto show_fields(auto const& value) -> void;

#line 45 "pure2-reflect.cpp2"
auto main() -> int;

//=== Cpp2 function definitions =================================================

#line 1 "pure2-reflect.cpp2"

#line 5 "pure2-reflect.cpp2"
    point::point(){}

    [[nodiscard]] constexpr auto point::_cpp2_reflect_name() -> std::string_view { return "point"; }
[[nodiscard]] constexpr auto point::_cpp2_reflect_field_names() -> std::array<std::string_view,2>{return { "x", "name" }; }
auto point::_cpp2_reflect_fields(auto& self, auto& visit) -> void{visit(std::string_view("x"), self.x);visit(std::string_view("name"), self.name);}
size::size(auto&& width_, auto&& height_)
requires (std::is_convertible_v<CPP2_TYPEOF(width_), std::add_const_t<int>&> && std::is_convertible_v<CPP2_TYPEOF(height_), std::add_const_t<int>&>) 
                                                                                      : width{ CPP2_FORWARD(width_) }
                                                                                      , height{ CPP2_FORWARD(height_) }{}
size::size(){}
[[nodiscard]] constexpr auto size::_cpp2_reflect_name() -> std::string_view { return "size"; }
[[nodiscard]] constexpr auto size::_cpp2_reflect_field_names() -> std::array<std::string_view,2>{return { "width", "height" }; }
auto size::_cpp2_reflect_fields(auto& self, auto& visit) -> void{visit(std::string_view("width"), self.width);visit(std::string_view("height"), self.height);}

#line 16 "pure2-reflect.cpp2"
    nothing::nothing(){}

    [[nodiscard]] constexpr auto nothing::_cpp2_reflect_name() -> std::string_view { return "nothing"; }
[[nodiscard]] constexpr auto nothing::_cpp2_reflect_field_names() -> std::array<std::string_view,0>{return {  }; }
auto nothing::_cpp2_reflect_fields(auto& self, auto& visit) -> void{}

constexpr color::color(cpp2::impl::in<cpp2::i64> _val)
                                                          : _value{ cpp2::unchecked_narrow<cpp2::i8>(_val) } {  }

constexpr auto color::operator=(cpp2::impl::in<cpp2::i64> _val) -> color&  { 
                                                          _value = cpp2::unchecked_narrow<cpp2::i8>(_val);
                                                          return *this; }
inline CPP2_CONSTEXPR color color::red{ 0 };

inline CPP2_CONSTEXPR color color::green{ 1 };

inline CPP2_CONSTEXPR color color::blue{ 2 };

[[nodiscard]] constexpr auto color::get_raw_value() const& -> cpp2::i8 { return _value; }
constexpr color::color()
                                        : _value{ red._value }{}
constexpr color::color(color const& that)
                                              : _value{ that._value }{}
constexpr auto color::operator=(color const& that) -> color& {
                                              _value = that._value;
                                              return *this;}
constexpr color::color(color&& that) noexcept
                                              : _value{ std::move(that)._value }{}
constexpr auto color::operator=(color&& that) noexcept -> color& {
                                              _value = std::move(that)._value;
                                              return *this;}
[[nodiscard]] auto color::to_string_impl(cpp2::impl::in<std::string_view> prefix) const& -> std::string{

    auto pref {cpp2::to_string(prefix)}; 
    if ((*this) == color::red) {return pref + "red"; }
    if ((*this) == color::green) {return pref + "green"; }
    if ((*this) == color::blue) {return cpp2::move(pref) + "blue"; }
    return "invalid color value"; 
    }

    [[nodiscard]] auto color::to_string() const& -> std::string { return to_string_impl(""); }
[[nodiscard]] auto color::to_code() const& -> std::string { return to_string_impl("color::"); }
[[nodiscard]] auto color::from_string(cpp2::impl::in<std::string_view> s) -> color{

    auto x {s}; 
    if ("red" == x) {return color::red; }
    else {if ("green" == x) {return color::green; }
    else {if ("blue" == cpp2::move(x)) {return color::blue; }
#line 1 "pure2-reflect.cpp2"
}}
CPP2_UFCS(report_violation)(cpp2::type_safety, CPP2_UFCS(c_str)(("can't convert string '" + cpp2::to_string(s) + "' to enum of type color")));
return color::red; 
}

[[nodiscard]] auto color::from_code(cpp2::impl::in<std::string_view> s) -> color{
std::string str {s}; return from_string(cpp2::string_util::replace_all(cpp2::move(str), "color::", "")); }
[[nodiscard]] constexpr auto color::_cpp2_reflect_name() -> std::string_view { return "color"; }
[[nodiscard]] constexpr auto color::_cpp2_reflect_enumerators() -> std::array<cpp2::refl::enumerator<color>,3>{return { cpp2::refl::enumerator<color>("red", color::red), cpp2::refl::enumerator<color>("green", color::green), cpp2::refl::enumerator<color>("blue", color::blue) }; }

#line 24 "pure2-reflect.cpp2"
    template <typename T> box<T>::box(){}

    template <typename T> [[nodiscard]] constexpr auto box<T>::_cpp2_reflect_name() -> std::string_view { return "box"; }
template <typename T> [[nodiscard]] constexpr auto box<T>::_cpp2_reflect_field_names() -> std::array<std::string_view,1>{return { "content" }; }
template <typename T> auto box<T>::_cpp2_reflect_fields(auto& self, auto& visit) -> void{visit(std::string_view("content"), self.content);}

constexpr permission::permission(cpp2::impl::in<cpp2::i64> _val)
                                                          : _value{ cpp2::unchecked_narrow<cpp2::u8>(_val) } {  }

constexpr auto permission::operator=(cpp2::impl::in<cpp2::i64> _val) -> permission&  { 
                                                          _value = cpp2::unchecked_narrow<cpp2::u8>(_val);
                                                          return *this; }
constexpr auto permission::operator|=(permission const& that) & -> decltype(auto) { return _value |= that._value; }
constexpr auto permission::operator&=(permission const& that) & -> decltype(auto) { return _value &= that._value; }
constexpr auto permission::operator^=(permission const& that) & -> decltype(auto) { return _value ^= that._value; }
[[nodiscard]] constexpr auto permission::operator|(permission const& that) const& -> permission { return _value | that._value; }
[[nodiscard]] constexpr auto permission::operator&(permission const& that) const& -> permission { return _value & that._value; }
[[nodiscard]] constexpr auto permission::operator^(permission const& that) const& -> permission { return _value ^ that._value; }
[[nodiscard]] constexpr auto permission::has(permission const& that) const& -> bool { return _value & that._value; }
constexpr auto permission::set(permission const& that) & -> void{_value |= that._value;}
constexpr auto permission::clear(permission const& that) & -> void{_value &= ~that._value;}
inline CPP2_CONSTEXPR permission permission::read{ 1 };

inline CPP2_CONSTEXPR permission permission::write{ 2 };

inline CPP2_CONSTEXPR permission permission::none{ 0 };

[[nodiscard]] constexpr auto permission::get_raw_value() const& -> cpp2::u8 { return _value; }
constexpr permission::permission()
                                        : _value{ none._value }{}
constexpr permission::permission(permission const& that)
                                              : _value{ that._value }{}
constexpr auto permission::operator=(permission const& that) -> permission& {
                                              _value = that._value;
                                              return *this;}
constexpr permission::permission(permission&& that) noexcept
                                              : _value{ std::move(that)._value }{}
constexpr auto permission::operator=(permission&& that) noexcept -> permission& {
                                              _value = std::move(that)._value;
                                              return *this;}
[[nodiscard]] auto permission::to_string_impl(cpp2::impl::in<std::string_view> prefix, cpp2::impl::in<std::string_view> separator) const& -> std::string{

    std::string ret {"("}; 

    std::string sep {}; 
    if ((*this) == none) {return "(none)"; }

    auto pref {cpp2::to_string(prefix)}; 
    if (((*this) & permission::read) == permission::read) {ret += sep + pref + "read";sep = separator;}
    if (((*this) & permission::write) == permission::write) {ret += sep + cpp2::move(pref) + "write";sep = separator;}
    return cpp2::move(ret) + ")"; 
    }

    [[nodiscard]] auto permission::to_string() const& -> std::string { return to_string_impl("", ", "); }
[[nodiscard]] auto permission::to_code() const& -> std::string { return to_string_impl("permission::", " | "); }
[[nodiscard]] auto permission::from_string(cpp2::impl::in<std::string_view> s) -> permission{

    auto ret {none}; 
    do {{
    for ( auto const& x : cpp2::string_util::split_string_list(s) ) {
    if ("read" == x) {ret |= permission::read;}
    else {if ("write" == x) {ret |= permission::write;}
    else {if ("none" == x) {ret |= permission::none;}
    else {goto BREAK_outer;}
#line 1 "pure2-reflect.cpp2"
}}
}

return ret; 
} CPP2_CONTINUE_BREAK(outer) }
 while ( 
false
);
CPP2_UFCS(report_violation)(cpp2::type_safety, CPP2_UFCS(c_str)(("can't convert string '" + cpp2::to_string(s) + "' to flag_enum of type permission")));
return permission::none; 
}

[[nodiscard]] auto permission::from_code(cpp2::impl::in<std::string_view> s) -> permission{
std::string str {s}; return from_string(cpp2::string_util::replace_all(cpp2::move(str), "permission::", "")); }
[[nodiscard]] constexpr auto permission::_cpp2_reflect_name() -> std::string_view { return "permission"; }
[[nodiscard]] constexpr auto permission::_cpp2_reflect_enumerators() -> std::array<cpp2::refl::enumerator<permission>,3>{return { cpp2::refl::enumerator<permission>("read", permission::read), cpp2::refl::enumerator<permission>("write", permission::write), cpp2::refl::enumerator<permission>("none", permission::none) }; }

#line 29 "pure2-reflect.cpp2"
template<typename T> auto show_type() -> void
{
    std::cout << cpp2::refl::type_name<T>() << " has " << cpp2::refl::field_count<T>() << " fields:";
    for ( auto const& name : cpp2::refl::field_names<T>() ) {
        std::cout << " " << name;
    }
    std::cout << "\n";
}

#line 38 "pure2-reflect.cpp2"
auto show_fields(auto const& value) -> void
{
    cpp2::refl::for_each_field(value, [](auto const& name, auto const& field) -> void{
        std::cout << "    " << name << " = " << field << "\n";
    });
}

#line 45 "pure2-reflect.cpp2"
auto main() -> int
{
    show_type<point>();
    show_type<size>();
    show_type<nothing>();
    show_type<box<int>>();

    point p {}; 
    show_fields(cpp2::move(p));

    size s {4, 5}; 
    cpp2::refl::for_each_field(s, [](auto const& name, auto& field) -> void{
        static_cast<void>(name);
        field *= 10;
    });
    show_fields(cpp2::move(s));

    std::cout << cpp2::refl::type_name<color>() << ":";
    for ( auto const& e : cpp2::refl::enumerators<color>() ) {
        std::cout << " " << e.name << "=" << cpp2::impl::as_<int>(CPP2_UFCS(get_raw_value)(e.value));
    }
    std::cout << "\n" << cpp2::refl::type_name<permission>() << ":";
    for ( auto const& e : cpp2::refl::enumerators<permission>() ) {
        std::cout << " " << e.name << "=" << cpp2::impl::as_<int>(CPP2_UFCS(get_raw_value)(e.value));
    }
    std::cout << "\n";
}

