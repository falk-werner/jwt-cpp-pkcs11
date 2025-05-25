#include "jwt-pkcs11/jwt-pkcs11.hpp"
#include <gtest/gtest.h>

#include <openssl/engine.h>

TEST(jwt, create_default)
{
    auto token = jwt::create()
        .set_type("JWT")
        .set_issuer("me")
        .set_payload_claim("who", jwt::claim(std::string("foo")))
        .sign(jwt::algorithm::hs256("secret"));

    auto verifier = jwt::verify()
        .with_issuer("me")
        .allow_algorithm(jwt::algorithm::hs256("secret"));
    
    auto decoded_token = jwt::decode(token);
    verifier.verify(decoded_token);
    
}

TEST(jwt, create_pkcs11)
{
    auto token = jwt::create()
        .set_type("JWT")
        .set_issuer("me")
        .set_payload_claim("who", jwt::claim(std::string("foo")))
        .sign(jwt::pkcs11::rs256("1001", "1234"));

    std::cout << token << std::endl;

    auto verifier = jwt::verify()
        .with_issuer("me")
        .allow_algorithm(jwt::pkcs11::rs256("1001", "1234"));
    
    auto decoded_token = jwt::decode(token);
    verifier.verify(decoded_token);
}
