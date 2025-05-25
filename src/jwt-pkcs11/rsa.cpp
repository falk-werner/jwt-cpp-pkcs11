#include "jwt-pkcs11/jwt-pkcs11.hpp"
#include <openssl/engine.h>
#include <openssl/evp.h>

#include <stdexcept>

namespace
{

jwt::helper::evp_pkey_handle load_private_key_from_pkcs11(
    const std::string & key,
    const std::string & pin,
    const std::string & module_path)
{
    ENGINE_load_builtin_engines();
    ENGINE * engine = ENGINE_by_id("pkcs11");
    if (nullptr == engine)
    {
        throw std::runtime_error("failed to load PKCS#11 engine");
    }

    if (0 == ENGINE_init(engine))
    {
        ENGINE_free(engine);
        throw std::runtime_error("failed to init PKCS#11 engine");
    }

    if (!module_path.empty())
    {
        if (0 == ENGINE_ctrl_cmd_string(engine, "MODULE_PATH", module_path.c_str(), 0))
        {
            ENGINE_finish(engine);
            ENGINE_free(engine);
            throw std::runtime_error("failed to set PKCS#11 module path");
        }
    }

    if (!pin.empty())
    {
        if (0 == ENGINE_ctrl_cmd_string(engine, "PIN", pin.c_str(), 0))
        {
            ENGINE_finish(engine);
            ENGINE_free(engine);
            throw std::runtime_error("failed to set PKCS#11 PIN");
        }
    }

    EVP_PKEY * private_key = ENGINE_load_private_key(engine, "1001", nullptr, nullptr);    
    if (nullptr == private_key)
    {
        ENGINE_finish(engine);
        ENGINE_free(engine);
        throw std::runtime_error("failed to get PKCS#11 private key");
    }

    ENGINE_finish(engine);
    ENGINE_free(engine);

    return jwt::helper::evp_pkey_handle(private_key);
}

}

namespace jwt::pkcs11
{

rs256::rs256(
    const std::string & key,
    const std::string & pin,
    const std::string & module_path)
: pkey(load_private_key_from_pkcs11(key, pin, module_path))
{

}

std::string rs256::sign(std::string const & data, std::error_code& ec) const
{
    ec.clear();
    auto ctx = helper::make_evp_md_ctx();
    if (!ctx) {
        ec = error::signature_generation_error::create_context_failed;
        return {};
    }
    if (!EVP_SignInit(ctx.get(), EVP_sha256())) {
        ec = error::signature_generation_error::signinit_failed;
        return {};
    }

    std::string res(EVP_PKEY_size(pkey.get()), '\0');
    unsigned int len = 0;

    if (!EVP_SignUpdate(ctx.get(), data.data(), data.size())) {
        ec = error::signature_generation_error::signupdate_failed;
        return {};
    }
    if (EVP_SignFinal(ctx.get(), (unsigned char*)res.data(), &len, pkey.get()) == 0) {
        ec = error::signature_generation_error::signfinal_failed;
        return {};
    }

    res.resize(len);
    return res;
}

void rs256::verify(const std::string& data, const std::string& signature, std::error_code& ec) const
{
    ec.clear();
    auto ctx = helper::make_evp_md_ctx();
    if (!ctx) {
        ec = error::signature_verification_error::create_context_failed;
        return;
    }
    if (!EVP_VerifyInit(ctx.get(), EVP_sha256())) {
        ec = error::signature_verification_error::verifyinit_failed;
        return;
    }
    if (!EVP_VerifyUpdate(ctx.get(), data.data(), data.size())) {
        ec = error::signature_verification_error::verifyupdate_failed;
        return;
    }
    auto res = EVP_VerifyFinal(ctx.get(), reinterpret_cast<const unsigned char*>(signature.data()),
                                static_cast<unsigned int>(signature.size()), pkey.get());
    if (res != 1) {
        ec = error::signature_verification_error::verifyfinal_failed;
        return;
    }
}

std::string rs256::name() const
{
    return "RS256";
}


}