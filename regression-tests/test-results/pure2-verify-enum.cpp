
#define CPP2_INCLUDE_STD         Yes

//=== Cpp2 type declarations ====================================================


#include "cpp2util.h"

#line 1 "pure2-verify-enum.cpp2"
class json_kind;
#line 2 "pure2-verify-enum.cpp2"


//=== Cpp2 type definitions and function declarations ===========================

#line 1 "pure2-verify-enum.cpp2"
class json_kind {
private: cpp2::i8 _value; private: constexpr json_kind(cpp2::impl::in<cpp2::i64> _val);

private: constexpr auto operator=(cpp2::impl::in<cpp2::i64> _val) -> json_kind& ;
public: static const json_kind null_value;
public: static const json_kind boolean;
public: static const json_kind array;
public: [[nodiscard]] constexpr auto get_raw_value() const& -> cpp2::i8;
public: constexpr explicit json_kind();
public: constexpr json_kind(json_kind const& that);
public: constexpr auto operator=(json_kind const& that) -> json_kind& ;
public: constexpr json_kind(json_kind&& that) noexcept;
public: constexpr auto operator=(json_kind&& that) noexcept -> json_kind& ;
public: [[nodiscard]] auto operator<=>(json_kind const& that) const& -> std::strong_ordering = default;
public: [[nodiscard]] auto to_string_impl(cpp2::impl::in<std::string_view> prefix) const& -> std::string;
public: [[nodiscard]] auto to_string() const& -> std::string;
public: [[nodiscard]] auto to_code() const& -> std::string;
public: [[nodiscard]] static auto from_string(cpp2::impl::in<std::string_view> s) -> json_kind;
public: [[nodiscard]] static auto from_code(cpp2::impl::in<std::string_view> s) -> json_kind;

#line 1 "pure2-verify-enum.cpp2"
};

[[nodiscard]] constexpr auto is_leaf(cpp2::impl::in<json_kind> k) -> bool;
using fresh_ret = json_kind;


#line 7 "pure2-verify-enum.cpp2"
[[nodiscard]] auto fresh() -> fresh_ret;

#line 11 "pure2-verify-enum.cpp2"
auto main() -> int;

//=== Cpp2 function definitions =================================================

#line 1 "pure2-verify-enum.cpp2"

#line 1 "pure2-verify-enum.cpp2"

constexpr json_kind::json_kind(cpp2::impl::in<cpp2::i64> _val)
                                                          : _value{ cpp2::unchecked_narrow<cpp2::i8>(_val) } {  }
constexpr auto json_kind::operator=(cpp2::impl::in<cpp2::i64> _val) -> json_kind&  { 
                                                          _value = cpp2::unchecked_narrow<cpp2::i8>(_val);
                                                          return *this; }
inline CPP2_CONSTEXPR json_kind json_kind::null_value{ 0 };

inline CPP2_CONSTEXPR json_kind json_kind::boolean{ 1 };

inline CPP2_CONSTEXPR json_kind json_kind::array{ 2 };

[[nodiscard]] constexpr auto json_kind::get_raw_value() const& -> cpp2::i8 { return _value; }
constexpr json_kind::json_kind()
                                        : _value{ null_value._value }{}
constexpr json_kind::json_kind(json_kind const& that)
                                              : _value{ that._value }{}
constexpr auto json_kind::operator=(json_kind const& that) -> json_kind& {
                                              _value = that._value;
                                              return *this;}
constexpr json_kind::json_kind(json_kind&& that) noexcept
                                              : _value{ std::move(that)._value }{}
constexpr auto json_kind::operator=(json_kind&& that) noexcept -> json_kind& {
                                              _value = std::move(that)._value;
                                              return *this;}
[[nodiscard]] auto json_kind::to_string_impl(cpp2::impl::in<std::string_view> prefix) const& -> std::string{

auto pref {cpp2::to_string(prefix)}; 
if ((*this) == json_kind::null_value) {return pref + "null_value"; }
if ((*this) == json_kind::boolean) {return pref + "boolean"; }
if ((*this) == json_kind::array) {return cpp2::move(pref) + "array"; }
return "invalid json_kind value"; 
}

[[nodiscard]] auto json_kind::to_string() const& -> std::string { return to_string_impl(""); }
[[nodiscard]] auto json_kind::to_code() const& -> std::string { return to_string_impl("json_kind::"); }
[[nodiscard]] auto json_kind::from_string(cpp2::impl::in<std::string_view> s) -> json_kind{

auto x {s}; 
if ("null_value" == x) {return json_kind::null_value; }
else {if ("boolean" == x) {return json_kind::boolean; }
else {if ("array" == cpp2::move(x)) {return json_kind::array; }
#line 1 "pure2-verify-enum.cpp2"
}}
CPP2_UFCS(report_violation)(cpp2::type_safety, CPP2_UFCS(c_str)(("can't convert string '" + cpp2::to_string(s) + "' to enum of type json_kind")));
return json_kind::null_value; 
}

[[nodiscard]] auto json_kind::from_code(cpp2::impl::in<std::string_view> s) -> json_kind{
std::string str {s}; return from_string(cpp2::string_util::replace_all(cpp2::move(str), "json_kind::", "")); }

#line 3 "pure2-verify-enum.cpp2"
[[nodiscard]] constexpr auto is_leaf(cpp2::impl::in<json_kind> k) -> bool { 

return k == json_kind::null_value || k == json_kind::boolean;  }

#line 7 "pure2-verify-enum.cpp2"
[[nodiscard]] auto fresh() -> fresh_ret

{
    json_kind k {}; return k; }

#line 11 "pure2-verify-enum.cpp2"
auto main() -> int { std::cout << is_leaf(json_kind::boolean) << "\n";  }

