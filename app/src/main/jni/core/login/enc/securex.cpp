#include <iostream>
#include "securex_aes.hpp"
#include "base64.h"
#include "securex.h"
                      
#include <string>
#include <sstream>
#include <iomanip>
#include <cassert>
#include <cctype>
#include <map>
using namespace std;

string SecureX::encryptme(string strSrc, std::string key, std::string iv)
{
	
	size_t length = strSrc.length();
	int block_num = length / BLOCK_SIZE + 1;
	char *szDataIn = new char[block_num * BLOCK_SIZE + 1];
	memset(szDataIn, 0x00, block_num * BLOCK_SIZE + 1);
	strcpy(szDataIn, strSrc.c_str());

	int k = length % BLOCK_SIZE;
	int j = length / BLOCK_SIZE;
	int padding = BLOCK_SIZE - k;
	for (int i = 0; i < padding; i++)
	{
		szDataIn[j * BLOCK_SIZE + k + i] = padding;
	}
	szDataIn[block_num * BLOCK_SIZE] = '\0';
	char *szDataOut = new char[block_num * BLOCK_SIZE + 1];
	memset(szDataOut, 0, block_num * BLOCK_SIZE + 1);

	SecureX_Aes aes;
	SecureX_base64 base64;                                 
	aes.MakeKey(key.c_str(), iv.c_str(), 16, 16);
	aes.Encrypt(szDataIn, szDataOut, block_num * BLOCK_SIZE, SecureX_Aes::CBC);
	string str = base64.base64_encode((unsigned char *)szDataOut,
									  block_num * BLOCK_SIZE);
	delete[] szDataIn;
	delete[] szDataOut;
	
	
std::ostringstream oss;

for (unsigned char ch : str)
    {
        oss << std::hex << std::setw(2) << std::setfill('0') << (int)ch;
    }
	
	str = oss.str();
	
	reverse(str.begin(), str.end());
	
	return str;
}

string SecureX::decryptme(string strSrc, std::string key, std::string iv)
{
	reverse(strSrc.begin(), strSrc.end());
	std::string s = strSrc;
assert(s.length() % 2 == 0);

    std::string sOut;
    sOut.reserve(s.length()/2);

    std::string extract;
    for (std::string::const_iterator pos = s.begin(); pos<s.end(); pos += 2)
    {
        extract.assign(pos, pos+2);
        sOut.push_back(std::stoi(extract, nullptr, 16));
    }
    strSrc = sOut;
	
	SecureX_base64 base64;
	string strData = base64.base64_decode(strSrc);
	size_t length = strData.length();
	char *szDataIn = new char[length + 1];
	memcpy(szDataIn, strData.c_str(), length + 1);
	char *szDataOut = new char[length + 1];
	memcpy(szDataOut, strData.c_str(), length + 1);

	SecureX_Aes aes;
	aes.MakeKey(key.c_str(), iv.c_str(), 16, 16);
	aes.Decrypt(szDataIn, szDataOut, length, SecureX_Aes::CBC);

	if (0x00 < szDataOut[length - 1] <= 0x16)
	{
		int tmp = szDataOut[length - 1];
		for (int i = length - 1; i >= length - tmp; i--)
		{
			if (szDataOut[i] != tmp)
			{
				memset(szDataOut, 0, length);
				break;
			}
			else
				szDataOut[i] = 0;
		}
	}
	string strDest(szDataOut);
	delete[] szDataIn;
	delete[] szDataOut;

	return strDest;
}

std::string SecureX::random_string(int len)
{
	static const std::string allowed_chars{("ABCDFGHJKLMNPQRSTVWXZabcdfghjklmnpqrstvwxz")};
	static thread_local std::default_random_engine randomEngine(std::random_device{}());
	static thread_local std::uniform_int_distribution<int> randomDistribution(0, allowed_chars.size() - 1);
	std::string id(len ? len : 32, '\0');
	for (std::string::value_type &c : id)
	{
		c = allowed_chars[randomDistribution(randomEngine)];
	}
	return id;
}
char SecureX::random_char(int len)
{
	static const std::string allowed_chars{("abcdfghjklmnpqrstvwxz")};
	static thread_local std::default_random_engine randomEngine(std::random_device{}());
	static thread_local std::uniform_int_distribution<int> randomDistribution(0, allowed_chars.size() - 1);
	std::string id(len ? len : 32, '\0');
	for (std::string::value_type &c : id)
	{
		c = allowed_chars[randomDistribution(randomEngine)];
	}
	char folt = id[0];
	return folt;
}
std::string SecureX::random_num(int len)
{
	static const std::string allowed_chars{("0123456789abcdef")};
	static thread_local std::default_random_engine randomEngine(std::random_device{}());
	static thread_local std::uniform_int_distribution<int> randomDistribution(0, allowed_chars.size() - 1);
	std::string id(len ? len : 32, '\0');
	for (std::string::value_type &c : id)
	{
		c = allowed_chars[randomDistribution(randomEngine)];
	}
	return id;
}
std::string SecureX::random_string2(int len)
{
	static const std::string allowed_chars{("��3��xI�m'+���")};
	static thread_local std::default_random_engine randomEngine(std::random_device{}());
	static thread_local std::uniform_int_distribution<int> randomDistribution(0, allowed_chars.size() - 1);
	std::string id(len ? len : 32, '\0');
	for (std::string::value_type &c : id)
	{
		c = allowed_chars[randomDistribution(randomEngine)];
	}
	return id;
}
