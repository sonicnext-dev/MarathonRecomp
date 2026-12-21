#include <api/Marathon.h>
#include <os/logger.h>
#include <zlib.h>

bool zlib_uncompress(uint8_t* out, uint32_t outSize, uint8_t* in, uint32_t inSize)
{
    uLongf outLen = outSize;
    if (const int ret = uncompress(out, &outLen, in, inSize); ret != Z_OK)
    {
        LOGF_ERROR("Error: {}", ret);
        return false;
    }

    return true;
}

GUEST_FUNCTION_HOOK(sub_825BE758, zlib_uncompress);
