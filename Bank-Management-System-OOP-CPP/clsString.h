#pragma once
#include <iostream>
#include <string>
#include <vector>
using namespace std;


class clsString
{
    string _Value;


public:
    clsString() { _Value = ""; }

    clsString(string Value) { _Value = Value; }


    void SetValue(string Value) { _Value = Value; }

    string GetValue() { return _Value; }

    __declspec (property(get = GetValue, put = SetValue))string Value;


    static string UpperAllLetters(string String)
    {

        for (short i = 0; i < String.length(); i++)
        {
            if (String[i] != ' ')
                String[i] = toupper(String[i]);
        }

        return String;
    }


    void UpperAllLetters()
    {
        _Value = UpperAllLetters(_Value);
    }


    static string LowerAllLetters(string String)
    {

        for (short i = 0; i < String.length(); i++)
        {
            if (String[i] != ' ')
                String[i] = tolower(String[i]);
        }

        return String;
    }


    void LowerAllLetters()
    {
        _Value = LowerAllLetters(_Value);
    }

    static string UpperLetterOfEachWord(string String)
    {
        bool isFirstLetter = true;
        for (short i = 0; i < String.length(); i++)
        {
            if (String[i] != ' ' && isFirstLetter)
            {
                String[i] = toupper(String[i]);
            }

            isFirstLetter = (String[i] == ' ' ? true : false);
        }
        return String;

    }

    void UpperLetterOfEachWord()
    {
        _Value = UpperLetterOfEachWord(_Value);
    }


    static string LowerLetterOfEachWord(string String)
    {
        bool isFirstLetter = true;
        for (short i = 0; i < String.length(); i++)
        {
            if (String[i] != ' ' && isFirstLetter)
            {
                String[i] = tolower(String[i]);
            }

            isFirstLetter = (String[i] == ' ' ? true : false);
        }
        return String;

    }

    void LowerLetterOfEachWord()
    {
        _Value = LowerLetterOfEachWord(_Value);
    }

    static string InvertAllLetters(string String)
    {
        for (short i = 0; i < String.length(); i++)
        {
            String[i] = InvertChar(String[i]);
        }
        return String;
    }

    void InvertAllLetters()
    {
        _Value = InvertAllLetters(_Value);
    }


    static string TrimLeft(string String)
    {
        for (short i = 0; i < String.length(); i++)
        {
            if (String[i] != ' ')
                return String.substr(i, String.length() - i);
        }
        return "";
    }


    void TrimLeft()
    {
        _Value = TrimLeft(_Value);
    }


    static string TrimRight(string String)
    {
        for (short i = String.length() - 1; i >= 0; i--)
        {
            if (String[i] != ' ')
                return String.substr(0, i + 1);
        }

        return "";
    }

    void TrimRight()
    {
        _Value = TrimRight(_Value);
    }

    static string Trim(string String)
    {
        return TrimLeft(TrimRight(String));
    }

    void Trim()
    {
        _Value = Trim(_Value);
    }


    static string NumberToText(int Number)
    {
        if (Number == 0)
            return "";

        string ListOfNumbersFromOneToNineteen[20] =
        { "","One","Two","Three","Four","Five","Six","Seven","Eight","Nine","Ten",
        "Eleven","Twelve","Thirteen","Fourteen","Fifteen","Sixteen","Seventeen","Eighteen","Nineteen" };

        if (Number >= 1 && Number <= 19)
            return ListOfNumbersFromOneToNineteen[Number] + " ";

        string Tens[10] =
        { "","","Twenty","Thirthy","Forty","Fifty","Sixty","Seventy","Eighty","Ninety" };

        if (Number >= 20 && Number <= 99)
        {
            return Tens[Number / 10] + " " + NumberToText(Number % 10);
        }


        if (Number >= 100 && Number <= 199)
        {
            return "One Hundred " + NumberToText(Number % 100);
        }


        if (Number >= 200 && Number <= 999)
        {
            return NumberToText(Number / 100) + "Hundreds " + NumberToText(Number % 100);
        }

        if (Number >= 1000 && Number <= 1999)
        {
            return NumberToText(Number / 1000) + "Thousand " + NumberToText(Number % 1000);
        }


        if (Number >= 2000 && Number <= 1999999)
        {
            return NumberToText(Number / 1000) + "Thousands " + NumberToText(Number % 1000);
        }

        if (Number >= 1000000 && Number <= 1999999)
        {
            return NumberToText(Number / 1000000) + "Million " + NumberToText(Number % 1000000);
        }


        if (Number >= 2000000 && Number <= 999999999)
        {
            return NumberToText(Number / 1000000) + "Millions " + NumberToText(Number % 1000000);
        }

        if (Number >= 1000000000 && Number <= 1999999999)
        {
            return NumberToText(Number / 1000000000) + "Billion " + NumberToText(Number % 1000000000);
        }

        else
            return NumberToText(Number / 1000000000) + "Billions " + NumberToText(Number % 1000000000);
    }

    static vector<string> Split(string String, string delimt)
    {
        vector<string> vString;
        string Word = "";
        short pos = 0;

        while ((pos = String.find(delimt)) != String.npos)
        {
            Word = String.substr(0, pos);

            // if (Word != "")
            vString.push_back(Word);

            String.erase(0, pos + delimt.length());
        }

        if (String != "")
            vString.push_back(String);

        return vString;

    }

    vector<string> Split(string delimt)
    {
        return Split(_Value, delimt);
    }

    static vector<string> SplitFromLast(string String, string Delimt)
    {
        short pos = 0;
        string Word = "";
        vector<string>vStrings;

        while ((pos = String.find_last_of(Delimt)) != String.npos)
        {
            Word = String.substr(pos + 1, String.length());
            if (Word != "")
                vStrings.push_back(Word);

            String.erase(pos, String.length());
        }

        if (String != "")
            vStrings.push_back(String);

        return vStrings;
    }


    vector<string> SplitFromLast(string Delimt)
    {
        return SplitFromLast(_Value, Delimt);
    }


    static string JoinString(vector<string>vString, string delimt)
    {
        string String = "";

        for (string& s : vString)
        {
            String += s + delimt;
        }


        return String.substr(0, String.length() - delimt.length());
    }

    static  string JoinString(string arr[], short size, string delimt)
    {
        string String = "";

        for (short i = 0; i < size; i++)
        {
            String += arr[i] + delimt;
        }

        return String.substr(0, String.length() - delimt.length());

    }


    static string ReverseWords(string String)
    {
        vector<string>vStrings = SplitFromLast(String, " ");
        return JoinString(vStrings, " ");
    }


    static string ReplaceWords(string String, string StringToReplace, string ReplaceTo)
    {
        vector<string>vString = Split(String, " ");

        for (string& s : vString)
        {
            if ((s == StringToReplace) || (UpperAllLetters(s) == UpperAllLetters(StringToReplace)))
            {
                s = ReplaceTo;
            }
        }


        return JoinString(vString, " ");
    }

    void ReplaceWords(string StringToReplace, string ReplaceTo)
    {
        _Value = ReplaceWords(_Value, StringToReplace, ReplaceTo);
    }

    static string RemovePunctuations(string String)
    {

        for (short i = 0; i < String.length(); i++)
        {
            if (ispunct(String[i]))
            {
                String.erase(i, 1);
            }
        }
        return String;
    }


    void RemovePunctuations()
    {
        _Value = RemovePunctuations(_Value);
    }

    static short CountLowerLatters(string String)
    {
        short countLowerLetter = 0;

        for (short i = 0; i < String.length(); i++)
        {
            if (islower(String[i]))
                countLowerLetter++;
        }
        return countLowerLetter;
    }


    short CountLowerLatters()
    {
        return CountLowerLatters(_Value);
    }

    static short CountUpperLatters(string String)
    {
        short countUpperLetter = 0;

        for (short i = 0; i < String.length(); i++)
        {
            if (isupper(String[i]))
                countUpperLetter++;
        }
        return countUpperLetter;
    }

    short CountUpperLatters()
    {
        return CountUpperLatters(_Value);
    }

    enum enWhattoCount
    {
        LowerCase = 1, UpperCase = 2, AllLetters = 3, SpeicalCharacter = 4, Digits = 5
    };

    static bool isSpecialChar(char Char)
    {
        return (Char >= 33 && Char <= 47) || (Char == 64 || Char == 94 || Char == 96 || Char == 126);
    }


    static  bool isDigit(char Char)
    {
        return Char >= 48 && Char <= 57;
    }



    static bool isVowelCharacter(char Letter)
    {
        Letter = toupper(Letter);

        return ((Letter == 'A') || (Letter == 'E') || (Letter == 'I') || (Letter == 'O')
            || (Letter == 'U'));
    }

    static char InvertChar(char Char)
    {
        return (isupper(Char)) ? tolower(Char) : toupper(Char);
    }

    static short CountCharactersByType(string String, enWhattoCount Choice = AllLetters)
    {


        if (Choice == AllLetters)
            return String.length();

        short count = 0;
        for (short i = 0; i < String.length(); i++)
        {
            if (Choice == LowerCase && islower(String[i]))
                count++;

            else if (Choice == UpperCase && isupper(String[i]))
                count++;

            else if (Choice == SpeicalCharacter && isSpecialChar(String[i]))
                count++;

            else if (Choice == Digits && isDigit(String[i]))
                count++;
        }


        return count;
    }


    short CountCharactersByType(enWhattoCount Choice = AllLetters)
    {
        return CountCharactersByType(_Value, Choice);
    }


    static short CountLetterRepeated(string String, char Letter)
    {
        short count = 0;

        for (short i = 0; i < String.length(); i++)
        {
            if (String[i] == Letter)
                count++;
        }
        return count;
    }

    short CountLetterRepeated(char Letter)
    {
        return CountLetterRepeated(_Value, Letter);
    }


    static short CountVowelCharacters(string String)
    {
        short count = 0;

        for (short i = 0; i < String.length(); i++)
        {
            if (isVowelCharacter(String[i]))
                count++;
        }
        return count;
    }


    short CountVowelCharacters()
    {
        return CountVowelCharacters(_Value);
    }


    static short CountEachWord(string String)
    {
        string Word = "", delimt = " ";
        short pos = 0, WordCounter = 0;

        while ((pos = String.find(delimt)) != String.npos)
        {
            Word = String.substr(0, pos);

            if (Word != "")
                WordCounter++;

            String.erase(0, pos + delimt.length());

        }

        if (String != "")
            WordCounter++;


        return WordCounter;

    }


    short CountEachWord()
    {
        return CountEachWord(_Value);
    }

    static int Length(string String)
    {
        return String.length();
    }

    int Length()
    {
        return _Value.length();
    }



    static string  EncryptText(string Text, short EncryptionKey = 2)
    {

        for (int i = 0; i <= Text.length(); i++)
        {

            Text[i] = char((int)Text[i] + EncryptionKey);

        }

        return Text;

    }

    static string  DecryptText(string Text, short EncryptionKey = 2)
    {

        for (int i = 0; i <= Text.length(); i++)
        {

            Text[i] = char((int)Text[i] - EncryptionKey);

        }
        return Text;

    }
};