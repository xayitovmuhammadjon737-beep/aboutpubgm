
  
                                          
                    
  


#include <string>
class SecureX
{

public:
	static std::string random_string(int len);
	                                               
	static char random_char(int len = 1);
	static std::string random_num(int len);
	static std::string random_string2(int len);
	static std::string encryptme(std::string strSrc, std::string key, std::string iv);
	static std::string decryptme(std::string strSrc, std::string key, std::string iv);
};

