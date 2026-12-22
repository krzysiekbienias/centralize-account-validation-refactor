#include "password_policy.hpp"



string PasswordPolicy::lowerAscii(string text){
    for (char& ch : text){
        if (ch>='A' && ch<='Z'){
            ch=static_cast<char>(ch-'A'+'a');//convert to small
        }
    }
return text;    
}

//mozna zrobic bardziej idiomatycznie uzywajac transform

bool PasswordPolicy::setMinimumLength(int length){
    if (length<4 || length>20) return false;
    min_length_=length;
    return true;

}

bool PasswordPolicy::isValid(const string&username, const string &password) const{
    if(password.size()<min_length_|| lowerAscii(password).find(lowerAscii(username))!=string::npos){
        return false;
    }
    bool upper=false;//there is no upper
    bool digit=false;//there is no digit
    for (char ch:password){
        if(ch>='A' && ch<='Z') upper=true;//pojawila sie duza litera
        if(ch>='0' && ch<='9') digit=true;//pojawila sie cyfra
        //obie wymagane

    }
    return upper&& digit;
}