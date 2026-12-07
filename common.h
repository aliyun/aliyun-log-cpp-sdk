#ifndef __LOGV6_SDK_COMMON_H__
#define __LOGV6_SDK_COMMON_H__
#include <inttypes.h>
#include <iostream>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <string>
#include <sstream>
#include <vector>
#include "sls_namespace.h"

#define SHA256_INPUT_WORDS  16
#define SHA256_DIGEST_WORDS 8
#define SHA256_INPUT_BYTES  (SHA256_INPUT_WORDS*sizeof(uint32_t))
#define SHA256_DIGEST_BYTES (SHA256_DIGEST_WORDS*sizeof(uint32_t))

#define BIT_COUNT_WORDS     2
#define BIT_COUNT_BYTES     (BIT_COUNT_WORDS*sizeof(uint32_t))

namespace ALIYUN_LOG_SDK_NAMESPACE
{
/** Calculate Md5 for a byte stream,
* result is stored in md5[16]
*
* @param poolIn Input data
* @param inputBytesNum Length of input data
* @param md5[16] A 128-bit pool for storing md5
*/
void DoMd5(const uint8_t* poolIn, const uint64_t inputBytesNum, uint8_t md5[16]);
void Base64Encoding(std::istream&, std::ostream&, char makeupChar = '=',
        const char *alphabet = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/");

class SHA256
{
public:
    SHA256() { init(); }
    SHA256(const SHA256& s)
    {
        bits = s.bits;
        memcpy(H, s.H, sizeof(H));
        memcpy(M, s.M, sizeof(M));
        memcpy(digest, s.digest, sizeof(digest));
    }
    void init();
    void add(const uint8_t *data, size_t len);
    const uint8_t *result();
private:
    uint64_t bits;
    uint32_t H[SHA256_DIGEST_WORDS];
    uint8_t M[SHA256_INPUT_BYTES];
    uint8_t digest[SHA256_DIGEST_BYTES];

    static const uint32_t IV[SHA256_DIGEST_WORDS];
    static const uint32_t K[64];
    void transform(const uint8_t block[SHA256_INPUT_BYTES]);
};

class HmacSHA256
{
public:
    HmacSHA256(const uint8_t *key, size_t lkey);
    HmacSHA256(const HmacSHA256& hm) : in(hm.in), out(hm.out) {}

    void init(const uint8_t *key, size_t lkey);

    void add(const uint8_t *data, size_t len)
    {
        in.add(data, len);
    }

    const uint8_t *result()
    {
        out.add(in.result(), SHA256_DIGEST_BYTES);
        return out.result();
    }

private:
    SHA256 in, out;
};

class CompressAlgorithm
{
public:
    static bool CompressLz4(const std::string& src, std::string& dst);
    static bool CompressLz4(const char*  srcPtr,  const uint32_t srcSize, std::string& dest);
    static bool UncompressLz4(const std::string& src, const uint32_t rawSize, std::string& dst);
    static bool UncompressLz4(const char*  srcPtr,  const uint32_t srcSize, const uint32_t rawSize, std::string& dst);
};
std::string ToString(const int32_t& n); 
std::string ToString(const uint32_t& n); 
std::string ToString(const size_t&n);
std::string ToString(const int64_t& n);
std::string ToString(const bool& n);
}
#endif
