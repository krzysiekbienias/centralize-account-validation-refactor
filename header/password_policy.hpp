#pragma once
#include <string>

using std::string;

class PasswordPolicy{
    private:
        int min_length_=8;

        static string lowerAscii(string text);

    public:
        bool setMinimumLength(int lenght);//mozemy zmienic dlugisc na mniejsza 

        int getMinimumLength()const {
            return min_length_;
        }

        bool isValid(const string&username, const string &password) const;





};