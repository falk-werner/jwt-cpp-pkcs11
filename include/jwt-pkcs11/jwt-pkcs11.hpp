#ifndef JWT_PKCS11_HPP
#define JWT_PKCS11_HPP

#include <jwt-cpp/jwt.h>
#include <string>

namespace jwt::pkcs11
{

class rs256
{
public:
    explicit rs256(const std::string & key, const std::string & pin = "", const std::string & module_path = "");
    ~rs256() = default;
    std::string sign(std::string const & data, std::error_code& ec) const;
    void verify(const std::string& data, const std::string& signature, std::error_code& ec) const;
    std::string name() const;
private:
    jwt::helper::evp_pkey_handle pkey;
};

}

#endif
