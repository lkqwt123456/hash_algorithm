#pragma once
#ifndef MD5_H
#define MD5_H

#include <string>
#include <cstdint>

class MD5
{
public:
    MD5();
    MD5(const std::string& text);

    void update(const unsigned char* buf, size_t length);
    void update(const char* buf, size_t length);
    MD5& finalize();

    std::string hexdigest() const;

private:
    void init();
    void transform(const uint8_t block[64]);
    static void decode(uint32_t output[], const uint8_t input[], size_t len);
    static void encode(uint8_t output[], const uint32_t input[], size_t len);

private:
    bool finalized;

    uint8_t buffer[64];
    uint32_t count[2];
    uint32_t state[4];
    uint8_t digest[16];
};

std::string md5(const std::string str);

/* 用于一致性hash */
uint32_t md5_32(const std::string& str);

#endif
