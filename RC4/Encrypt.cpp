#include "Encrypt.h"
#include <string.h>

static void swap_byte(unsigned char *a, unsigned char *b)
{
    unsigned char swapByte = *a;
    *a = *b;
    *b = swapByte;
}

int GetKey(const unsigned char *pass, int pass_len, unsigned char *out)
{
    if (pass == 0 || out == 0)
        return -1;
    for (int i = 0; i < BOX_LEN; i++)
        out[i] = i;
    int j = 0;
    for (int i = 0; i < BOX_LEN; i++)
    {
        j = (pass[i % pass_len] + out[i] + j) % BOX_LEN;
        swap_byte(&out[i], &out[j]);
    }
    return 0;
}

int RC4(const unsigned char *data, int data_len, const unsigned char *key, int key_len, unsigned char *out, int *out_len)
{
    if (data == 0 || key == 0 || out == 0)
        return -1;
    unsigned char *mBox = new unsigned char[BOX_LEN];
    if (GetKey(key, key_len, mBox) != 0)
    {
        delete[] mBox;
        return -1;
    }
    int x = 0, y = 0;
    for (int k = 0; k < data_len; k++)
    {
        x = (x + 1) % BOX_LEN;
        y = (mBox[x] + y) % BOX_LEN;
        swap_byte(&mBox[x], &mBox[y]);
        out[k] = data[k] ^ mBox[(mBox[x] + mBox[y]) % BOX_LEN];
    }
    *out_len = data_len;
    delete[] mBox;
    return 0;
}

char *ByteToHex(const unsigned char *vByte, const int vLen)
{
    if (!vByte)
        return 0;
    char *tmp = new char[vLen * 2 + 1];
    for (int i = 0; i < vLen; i++)
    {
        int tmp2 = (int)(vByte[i]) / 16;
        tmp[i * 2] = (char)(tmp2 + ((tmp2 > 9) ? 'A' - 10 : '0'));
        tmp2 = (int)(vByte[i]) % 16;
        tmp[i * 2 + 1] = (char)(tmp2 + ((tmp2 > 9) ? 'A' - 10 : '0'));
    }
    tmp[vLen * 2] = '\0';
    return tmp;
}

unsigned char *HexToByte(const char *szHex)
{
    if (!szHex)
        return 0;
    int iLen = strlen(szHex);
    if (iLen <= 0 || 0 != iLen % 2)
        return 0;
    unsigned char *pbBuf = new unsigned char[iLen / 2];
    for (int i = 0; i < iLen / 2; i++)
    {
        int tmp1 = (int)szHex[i * 2] - (((int)szHex[i * 2] >= 'A') ? 'A' - 10 : '0');
        if (tmp1 >= 16)
        {
            delete[] pbBuf;
            return 0;
        }
        int tmp2 = (int)szHex[i * 2 + 1] - (((int)szHex[i * 2 + 1] >= 'A') ? 'A' - 10 : '0');
        if (tmp2 >= 16)
        {
            delete[] pbBuf;
            return 0;
        }
        pbBuf[i] = (tmp1 * 16 + tmp2);
    }
    return pbBuf;
}

char *Encrypt(const char *szSource, const char *szPassWord)
{
    if (szSource == 0 || szPassWord == 0)
        return 0;
    unsigned char *ret = new unsigned char[strlen(szSource)];
    int ret_len = 0;
    if (RC4((unsigned char *)szSource, strlen(szSource), (unsigned char *)szPassWord, strlen(szPassWord), ret, &ret_len) != 0)
    {
        delete[] ret;
        return 0;
    }
    char *ret2 = ByteToHex(ret, ret_len);
    delete[] ret;
    return ret2;
}

char *Decrypt(const char *szSource, const char *szPassWord)
{
    if (szSource == 0 || (strlen(szSource) % 2 != 0) || szPassWord == 0)
        return 0;
    unsigned char *src = HexToByte(szSource);
    if (!src)
        return 0;
    unsigned char *ret = new unsigned char[strlen(szSource) / 2 + 1];
    int ret_len = 0;
    if (RC4(src, strlen(szSource) / 2, (unsigned char *)szPassWord, strlen(szPassWord), ret, &ret_len) != 0)
    {
        delete[] src;
        delete[] ret;
        return 0;
    }
    ret[ret_len] = '\0';
    delete[] src;
    return (char *)ret;
}
