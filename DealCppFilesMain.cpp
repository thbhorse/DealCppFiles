/***************************************************************
 * Name:      DealCppFilesMain.cpp
 * Purpose:   Code for Application Frame
 * Author:    thb (qq1552989@126.com)
 * Created:   2025-10-01
 * Copyright: thb (kerysoft.com)
 * License:
 **************************************************************/

#include "DealCppFilesMain.h"
#include <wx/msgdlg.h>
#include <filesystem>
#include <iostream>
#include <fstream>
#include <regex>
#include <set>
#include <cctype>
#include <algorithm>
#include <iconv.h>

//(*InternalHeaders(DealCppFilesDialog)
#include <wx/intl.h>
#include <wx/string.h>
#include <wx/dirdlg.h>
//*)

//helper functions
enum wxbuildinfoformat {
    short_f, long_f };

wxString wxbuildinfo(wxbuildinfoformat format)
{
    wxString wxbuild(wxVERSION_STRING);

    if (format == long_f )
    {
#if defined(__WXMSW__)
        wxbuild << _T("-Windows");
#elif defined(__UNIX__)
        wxbuild << _T("-Linux");
#endif

#if wxUSE_UNICODE
        wxbuild << _T("-Unicode build");
#else
        wxbuild << _T("-ANSI build");
#endif // wxUSE_UNICODE
    }

    return wxbuild;
}

bool convert_encoding(const std::string& input, std::string& outStr, const char* from_charset, const char* to_charset);
bool ConvertFileToEncode(const std::string& filepath, const char *fromEncode, const char * toEncode);

//(*IdInit(DealCppFilesDialog)
const wxWindowID DealCppFilesDialog::ID_STATICTEXT1 = wxNewId();
const wxWindowID DealCppFilesDialog::ID_TEXTCTRL1 = wxNewId();
const wxWindowID DealCppFilesDialog::ID_STATICTEXT2 = wxNewId();
const wxWindowID DealCppFilesDialog::ID_TEXTCTRL2 = wxNewId();
const wxWindowID DealCppFilesDialog::ID_STATICTEXT3 = wxNewId();
const wxWindowID DealCppFilesDialog::ID_TEXTCTRL3 = wxNewId();
const wxWindowID DealCppFilesDialog::ID_STATICTEXT4 = wxNewId();
const wxWindowID DealCppFilesDialog::ID_STATICTEXT5 = wxNewId();
const wxWindowID DealCppFilesDialog::ID_BUTTON1 = wxNewId();
const wxWindowID DealCppFilesDialog::ID_BUTTON2 = wxNewId();
const wxWindowID DealCppFilesDialog::ID_BUTTON3 = wxNewId();
const wxWindowID DealCppFilesDialog::ID_STATICTEXT6 = wxNewId();
const wxWindowID DealCppFilesDialog::ID_BUTTON4 = wxNewId();
const wxWindowID DealCppFilesDialog::ID_BUTTON5 = wxNewId();
const wxWindowID DealCppFilesDialog::ID_BUTTON6 = wxNewId();
const wxWindowID DealCppFilesDialog::ID_BUTTON7 = wxNewId();
const wxWindowID DealCppFilesDialog::ID_BUTTON8 = wxNewId();
const wxWindowID DealCppFilesDialog::ID_BUTTON9 = wxNewId();
//*)

BEGIN_EVENT_TABLE(DealCppFilesDialog,wxDialog)
    //(*EventTable(DealCppFilesDialog)
    //*)
END_EVENT_TABLE()

DealCppFilesDialog::DealCppFilesDialog(wxWindow* parent,wxWindowID id)
{
    //(*Initialize(DealCppFilesDialog)
    Create(parent, wxID_ANY, _T("处理C++文件"), wxDefaultPosition, wxDefaultSize, wxDEFAULT_DIALOG_STYLE, _T("wxID_ANY"));
    SetClientSize(wxSize(977,760));
    StaticText1 = new wxStaticText(this, ID_STATICTEXT1, _T("路径"), wxPoint(16,24), wxSize(56,25), 0, _T("ID_STATICTEXT1"));
    TextPath = new wxTextCtrl(this, ID_TEXTCTRL1, wxEmptyString, wxPoint(80,16), wxSize(744,32), 0, wxDefaultValidator, _T("ID_TEXTCTRL1"));
    StaticText2 = new wxStaticText(this, ID_STATICTEXT2, _T("旧函数名:"), wxPoint(16,56), wxDefaultSize, 0, _T("ID_STATICTEXT2"));
    TextOldFunc = new wxTextCtrl(this, ID_TEXTCTRL2, wxEmptyString, wxPoint(232,56), wxSize(592,32), 0, wxDefaultValidator, _T("ID_TEXTCTRL2"));
    StaticText3 = new wxStaticText(this, ID_STATICTEXT3, _T("新函数表达式:"), wxPoint(24,112), wxDefaultSize, 0, _T("ID_STATICTEXT3"));
    TextNewFunc = new wxTextCtrl(this, ID_TEXTCTRL3, wxEmptyString, wxPoint(232,112), wxSize(592,192), wxTE_MULTILINE, wxDefaultValidator, _T("ID_TEXTCTRL3"));
    StaticText4 = new wxStaticText(this, ID_STATICTEXT4, _T("结果:"), wxPoint(16,336), wxDefaultSize, 0, _T("ID_STATICTEXT4"));
    StaticResult = new wxStaticText(this, ID_STATICTEXT5, wxEmptyString, wxPoint(88,328), wxSize(848,104), wxBORDER_SIMPLE, _T("ID_STATICTEXT5"));
    Button1 = new wxButton(this, ID_BUTTON1, _T("替换"), wxPoint(16,480), wxDefaultSize, 0, wxDefaultValidator, _T("ID_BUTTON1"));
    Button1->SetToolTip(_("Start to replace old function with a new."));
    Button2 = new wxButton(this, ID_BUTTON2, _T("退出"), wxPoint(688,480), wxDefaultSize, 0, wxDefaultValidator, _T("ID_BUTTON2"));
    Button3 = new wxButton(this, ID_BUTTON3, _T("关于"), wxPoint(816,480), wxDefaultSize, 0, wxDefaultValidator, _T("ID_BUTTON3"));
    StaticText5 = new wxStaticText(this, ID_STATICTEXT6, _("example:\nOld Function Name:\t\t_llseek\nNew Function Express: \t\tSetFilePointer((HANDLE)%1,%2,0,%3)\n\t\t\t\tSetFilePointer(%1,%2,0,%3=0\?FILE_BEGIN)"), wxPoint(64,608), wxSize(872,128), 0, _T("ID_STATICTEXT6"));
    Button4 = new wxButton(this, ID_BUTTON4, _("->UTF8"), wxPoint(136,480), wxDefaultSize, 0, wxDefaultValidator, _T("ID_BUTTON4"));
    Button4->SetToolTip(_("Convert all cpp file\'s encode to UTF-8"));
    Button5 = new wxButton(this, ID_BUTTON5, _("->GBK"), wxPoint(256,480), wxDefaultSize, 0, wxDefaultValidator, _T("ID_BUTTON5"));
    Button5->SetToolTip(_("Convert all cpp file\'s encode to GBK"));
    Button6 = new wxButton(this, ID_BUTTON6, _T("从makefile中找到依赖文件"), wxPoint(376,480), wxDefaultSize, 0, wxDefaultValidator, _T("ID_BUTTON6"));
    Button6->SetToolTip(_("Search the makefile file, list all dependents, and write to a file"));
    Button7 = new wxButton(this, ID_BUTTON7, _T("格式化"), wxPoint(16,528), wxDefaultSize, 0, wxDefaultValidator, _T("ID_BUTTON7"));
    Button8 = new wxButton(this, ID_BUTTON8, _T("浏览"), wxPoint(832,24), wxDefaultSize, 0, wxDefaultValidator, _T("ID_BUTTON8"));
    Button9 = new wxButton(this, ID_BUTTON9, _T("处理RC文件"), wxPoint(136,528), wxDefaultSize, 0, wxDefaultValidator, _T("ID_BUTTON9"));

    Connect(ID_BUTTON1, wxEVT_COMMAND_BUTTON_CLICKED, (wxObjectEventFunction)&DealCppFilesDialog::OnStartClick);
    Connect(ID_BUTTON2, wxEVT_COMMAND_BUTTON_CLICKED, (wxObjectEventFunction)&DealCppFilesDialog::OnQuit);
    Connect(ID_BUTTON3, wxEVT_COMMAND_BUTTON_CLICKED, (wxObjectEventFunction)&DealCppFilesDialog::OnAbout);
    Connect(ID_BUTTON4, wxEVT_COMMAND_BUTTON_CLICKED, (wxObjectEventFunction)&DealCppFilesDialog::OnToUTF8Click);
    Connect(ID_BUTTON5, wxEVT_COMMAND_BUTTON_CLICKED, (wxObjectEventFunction)&DealCppFilesDialog::OnToGBKClick);
    Connect(ID_BUTTON6, wxEVT_COMMAND_BUTTON_CLICKED, (wxObjectEventFunction)&DealCppFilesDialog::OnSearchMakefileClick);
    Connect(ID_BUTTON7, wxEVT_COMMAND_BUTTON_CLICKED, (wxObjectEventFunction)&DealCppFilesDialog::OnFormatClick);
    Connect(ID_BUTTON8, wxEVT_COMMAND_BUTTON_CLICKED, (wxObjectEventFunction)&DealCppFilesDialog::OnExploreClick);
    Connect(ID_BUTTON9, wxEVT_COMMAND_BUTTON_CLICKED, (wxObjectEventFunction)&DealCppFilesDialog::OnDealRcFile);
    //*)
}

DealCppFilesDialog::~DealCppFilesDialog()
{
    //(*Destroy(DealCppFilesDialog)
    //*)
}

void DealCppFilesDialog::OnQuit(wxCommandEvent& event)
{
    Close();
}

void DealCppFilesDialog::OnAbout(wxCommandEvent& event)
{
    wxString msg = wxbuildinfo(long_f);
    wxMessageBox(msg, _("Welcome to..."));
}

int DealCppFile(const std::string& filepath, const wxString& oldFunc, const wxString& newFunc);


int TraverseCppFiles(const wxString& mypath, const wxString& oldFunc, const wxString& newFunc, int& replaceCount) {
    int count = 0;
    namespace fs = std::filesystem;
    for (const auto& entry : fs::directory_iterator(mypath.ToStdString())) {
        std::string ext = entry.path().extension().string();
        std::transform(ext.begin(), ext.end(), ext.begin(), ::tolower); // 转为小写
        if (entry.is_regular_file() && (ext == ".cpp" || ext == ".h")) {
            count++;
            replaceCount += DealCppFile(entry.path().string(), oldFunc, newFunc);
        }
    }
    return count;
}

void DealCppFilesDialog::OnStartClick(wxCommandEvent& event)
{
    StaticResult->SetLabel("Processing...");
    wxString mypath = TextPath->GetValue();
    wxString oldFunc = TextOldFunc->GetValue();
    wxString newFunc = TextNewFunc->GetValue();
    int replaceCount = 0;
    int count = TraverseCppFiles(mypath, oldFunc, newFunc, replaceCount);
    StaticResult->SetLabel(wxString::Format("Processed %d cpp/h files, Replaced %d lines", count, replaceCount));
}

#include <list>
#include <sstream>

std::list<std::string> SplitParamsToList(const std::string& params) {
    std::list<std::string> paramList;
    std::stringstream ss(params);
    std::string item;
    while (std::getline(ss, item, ',')) {
        // 去除前后空格
        size_t start = item.find_first_not_of(" \t");
        size_t end = item.find_last_not_of(" \t");
        if (start != std::string::npos && end != std::string::npos)
            item = item.substr(start, end - start + 1);
        paramList.push_back(item);
    }
    return paramList;
}

int DealCppFile(const std::string& filepath, const wxString& oldFunc, const wxString& newFunc) {
    int lineNum = 0;
    int replaceCount = 0;
    std::ofstream log("DealCppFiles.log", std::ios::app);
    std::string newFuncName;
    std::list<std::string> newFuncParams;
    {
        std::string newFuncStr = newFunc.ToStdString();
        size_t paramStart = newFuncStr.find_first_of('(');
        size_t paramEnd = newFuncStr.find_last_of(')');
        if (paramStart != std::string::npos && paramEnd != std::string::npos && paramEnd > paramStart) {
            newFuncName = newFuncStr.substr(0, paramStart);
            std::string params = newFuncStr.substr(paramStart + 1, paramEnd - paramStart - 1);
            newFuncParams = SplitParamsToList(params);
        } else {
            newFuncName = newFuncStr; // 没有参数
        }
    }
    std::ifstream fileIn(filepath);
    if (!fileIn.is_open()) {
        return 0;
    }
    std::vector<std::string> lines; // 用于保存所有行
    std::string line;
    std::string oldFuncStr = oldFunc.ToStdString();
    std::regex funcRegex("\\b" + oldFuncStr + "\\b");
    while (std::getline(fileIn, line)) {
        lineNum++;
        std::smatch match;
        if (std::regex_search(line, match, funcRegex)) {//正则匹配函数名
            size_t pos = match.position(0);
            size_t endFun = std::string::npos;
            int kh = 0;
            for(size_t i=pos; i < line.length(); i++) {
                if(line[i] == '(')
                    kh++;
                else if(line[i] == ')') {
                    kh--;
                    if(kh == 0) {
                        endFun = i;
                        break;
                    }
                }
            }
            while(endFun == std::string::npos) {
                std::string nextLine;
                if (std::getline(fileIn, nextLine)) {
                    line += "\n" + nextLine;
                    lineNum++;
                    int kh = 0;
                    for(size_t i=pos; i < line.length(); i++) {
                        if(line[i] == '(')
                            kh++;
                        else if(line[i] == ')') {
                            kh--;
                            if(kh == 0) {
                                endFun = i;
                                break;
                            }
                        }
                    }
                } else {
                    break;
                }
            }
            if (endFun != std::string::npos) {
                size_t param_beg = line.find_first_of('(', pos);
                size_t param_end = std::string::npos;
                if(param_beg != std::string::npos) {
                    int kh = 0;
                    for(size_t i=1; i < endFun; i++) {
                        if(line[param_beg + i] == '(')
                            kh++;
                        else if(line[param_beg + i] == ')') {
                            kh--;
                            if(kh < 0) {
                                param_end = i + param_beg;
                                break;
                            }
                        }
                    }
                }
                if (param_beg != std::string::npos && param_end != std::string::npos && param_end > param_beg) {
                    bool notFit = false;
                    std::string params = line.substr(param_beg + 1, param_end - param_beg - 1);
                    std::list<std::string> oldParamList = SplitParamsToList(params);
                    int oldParamCount = oldParamList.size();
                    int newParamCount = newFuncParams.size();
                    std::list<std::string> newFuncParamsCopy = newFuncParams;
                    for(int j=0; j < newParamCount; j++) {
                        std::string newParam = *std::next(newFuncParamsCopy.begin(), j);
                        // 去除newParam中所有空格
                        newParam.erase(std::remove(newParam.begin(), newParam.end(), ' '), newParam.end());
                        size_t eque = newParam.find('=');
                        size_t ques = newParam.find('?');
                        size_t perc = newParam.find('%');
                        if(eque != std::string::npos && ques != std::string::npos && perc != std::string::npos && perc < eque && eque < ques) {
                            // 处理类似 %1=0?FILE_END 的三元表达式
                            int index = atoi(newParam.substr(perc + 1).c_str());
                            if(index <= oldParamCount && index >= 1) {
                                std::string oldParam = *std::next(oldParamList.begin(), index - 1);
                                std::string condi = newParam.substr(eque + 1, ques - eque - 1);
                                std::string newParam2 = newParam.substr(ques + 1);
                                if(condi == oldParam) {
                                    newParam = newParam2;
                                    size_t percentPos = newParam.find('%');
                                    if(percentPos != std::string::npos) {
                                        int index2 = atoi(newParam.substr(percentPos + 1).c_str());
                                        if(index2 <= oldParamCount && index2 >= 1) {
                                            oldParam = *std::next(oldParamList.begin(), index2 - 1);
                                            char key[10];
                                            sprintf(key, "%%%d", index2);
                                            newParam.replace(percentPos, strlen(key), oldParam);
                                        }
                                        else {
                                            //notFit = true;  有错误，但继续处理，编译器可以发现错误
                                        }
                                    }
                                } else {
                                    newParam = oldParam;
                                    notFit = true;
                                }
                                *std::next(newFuncParamsCopy.begin(), j) = newParam;
                            }
                            else {
                                // index 不合法，直接使用 newParam
                                notFit = true;
                            }
                        }
                        else if(perc != std::string::npos) {                     // 处理类似 %1, %2 的占位符
                            int index = atoi(newParam.substr(perc + 1).c_str());
                            if(index <= oldParamCount && index >= 1) {
                                std::string oldParam = *std::next(oldParamList.begin(), index - 1);
                                char key[10];
                                sprintf(key, "%%%d", index);
                                size_t keyPos = newParam.find(key);
                                if(keyPos != std::string::npos) {
                                    newParam.replace(keyPos, strlen(key), oldParam);
                                    *std::next(newFuncParamsCopy.begin(), j) = newParam;
                                }
                            }
                        }
                    }
                    std::string newParamsStr;
                    for (const auto& p : newFuncParamsCopy) {
                        if (!newParamsStr.empty()) {
                            newParamsStr += ", ";
                        }
                        newParamsStr += p;
                    }
                    size_t perc = newFuncName.find('%');
                    if(perc != std::string::npos) { // 处理函数名中的占位符
                        int index = atoi(newFuncName.substr(perc + 1).c_str());
                        if(index <= oldParamCount && index >= 1) {
                            std::string oldParam = *std::next(oldParamList.begin(), index - 1);
                            char key[10];
                            sprintf(key, "%%%d", index);
                            size_t keyPos = newFuncName.find(key);
                            if(keyPos != std::string::npos) {
                                newFuncName.replace(keyPos, strlen(key), oldParam);
                            }
                        }
                    }
                    if(!notFit) {//对于条件判断不符合的行，不进行替换
                        std::string newFuncWithParams = newFuncName + "(" + newParamsStr + ")";
                        line.replace(pos, param_end - pos + 1, newFuncWithParams);
                        replaceCount++;
                        log << "Replaced in file: " << filepath << " LineNum: " << lineNum << " Line: " << line << std::endl;
                    }
                }
            }
        }
        lines.push_back(line); // 保存处理后的行
    }
    fileIn.close();

    // 写回原文件
    if(replaceCount > 0) {
        std::ofstream fileOut(filepath, std::ios::trunc);
        for (const auto& l : lines) {
            fileOut << l << std::endl;
        }
        fileOut.close();
    }
    return replaceCount;
}

// 遍历目录下所有.cpp/.h文件并转为UTF-8
int ConvertAllFilesToUTF8(const wxString& mypath) {
    int count = 0;
    namespace fs = std::filesystem;
    for (const auto& entry : fs::directory_iterator(mypath.ToStdString())) {
        std::string ext = entry.path().extension().string();
        std::transform(ext.begin(), ext.end(), ext.begin(), ::tolower);
        if (entry.is_regular_file() && (ext == ".cpp" || ext == ".h")) {
            if(ConvertFileToEncode(entry.path().string(), "WINDOWS-936", "UTF-8")) {
                count++;
            }
        }
    }
    return count;
}

void DealCppFilesDialog::OnToUTF8Click(wxCommandEvent& event)
{
    StaticResult->SetLabel("Processing...");
    wxString mypath = TextPath->GetValue();
    int count = ConvertAllFilesToUTF8(mypath);
    StaticResult->SetLabel(wxString::Format("%d files converted to UTF-8.", count));
}

bool ConvertFileToEncode(const std::string& filepath, const char *fromEncode, const char * toEncode) {
    // 读取原文件内容（假设原编码为UTF-8）
    std::ifstream fileIn(filepath);
    if (!fileIn.is_open()) return false;
    std::vector<std::string> lines;
    std::string line;
    std::string gbk;
    int lineNum = 0;
    while(std::getline(fileIn, line)) {
        lineNum++;
        if(convert_encoding(line, gbk, fromEncode, toEncode))
            lines.push_back(gbk);
        else {
            std::cout << filepath.c_str() << ": " << lineNum << ": " << line.c_str() << std::endl;
            lines.push_back(line);
        }
    }
    fileIn.close();

    // 写回GBK编码
    std::ofstream fileOut(filepath, std::ios::trunc);
    if (fileOut.is_open()) {
        for(auto& line: lines)
            fileOut << line.c_str() << std::endl;
        fileOut.close();
        return true;
    }
    return false;
}

// 遍历目录下所有.cpp/.h文件并转为GBK
int ConvertAllFilesToGBK(const wxString& mypath) {
    int count = 0;
    namespace fs = std::filesystem;
    for (const auto& entry : fs::directory_iterator(mypath.ToStdString())) {
        std::string ext = entry.path().extension().string();
        std::transform(ext.begin(), ext.end(), ext.begin(), ::tolower);
        if (entry.is_regular_file() && (ext == ".cpp" || ext == ".h")) {
            if(ConvertFileToEncode(entry.path().string(), "UTF-8", "WINDOWS-936")) {
                count++;
            }
        }
    }
    return count;
}

void DealCppFilesDialog::OnToGBKClick(wxCommandEvent& event)
{
    StaticResult->SetLabel("Processing...");
    wxString mypath = TextPath->GetValue();
    int count = ConvertAllFilesToGBK(mypath);
    StaticResult->SetLabel(wxString::Format("%d files converted to GBK.", count));
}

// 从makefile中查找所有依赖的cpp文件名，存入set
bool FindCppFilesInMakefile(const std::string& makefilePath, std::set<std::string>& cppFiles, int& lineCount) {
    std::ifstream fin(makefilePath);
    if (!fin.is_open()) return false;
    std::string line;
    std::regex pattern(R"(:\s*([^\s]+\.(cpp|rc))\s*$)", std::regex_constants::icase);
    std::regex patternSpace(R"(^\s*$)");
    while (std::getline(fin, line)) {
        std::smatch match;
        if (std::regex_search(line, match, pattern)) {
            std::string cppFile = match[1].str();
            std::transform(cppFile.begin(), cppFile.end(), cppFile.begin(), ::tolower); // 转为小写
            cppFiles.insert(cppFile);
        }
        if(!std::regex_search(line, match, patternSpace)) {
            lineCount++;
        }
    }
    fin.close();
    return true;
}

// 从cpp中查找所有依赖的h文件名，存入set
bool FindHeadFilesInCpp(const std::string& cppFilePath, std::set<std::string>& cppFiles, int& lineCount) {
    std::ifstream fin(cppFilePath);
    if (!fin.is_open()) return false;
    std::string line;
    std::regex pattern(R"(^\s*#\s*include\s+\"(\S+.h)\"\s*$)", std::regex_constants::icase);
    std::regex patternSpace(R"(^\s*$)");
    while (std::getline(fin, line)) {
        std::smatch match;
        if (std::regex_search(line, match, pattern)) {
            std::string cppFile = match[1].str();
            std::transform(cppFile.begin(), cppFile.end(), cppFile.begin(), ::tolower); // 转为小写
            cppFiles.insert(cppFile);
        }
        if(!std::regex_search(line, match, patternSpace)) {
            lineCount++;
        }
    }
    fin.close();
    return true;
}

void DealCppFilesDialog::OnSearchMakefileClick(wxCommandEvent& event)
{
    StaticResult->SetLabel("Processing...");
    wxString mypath = TextPath->GetValue();
    std::set<std::string> cppFiles;
    int lineCount = 0;
    if(!FindCppFilesInMakefile(mypath.ToStdString(), cppFiles, lineCount)) {
        StaticResult->SetLabel("Failed to open makefile.");
        return;
    }
    size_t endpos = mypath.ToStdString().find_last_of("\\/");
    if(endpos != std::string::npos) {
        mypath = mypath.Left(endpos + 1);
    } else {
        mypath = ".\\";
    }
    std::set<std::string> headFiles;
    for(auto it = cppFiles.begin(); it != cppFiles.end(); ) {
        std::string fullPath = mypath.ToStdString() + *it;
        if(FindHeadFilesInCpp(fullPath, headFiles, lineCount)) {
            ++it;
        } else {
            it = cppFiles.erase(it); // 文件不存在或无法打开，移除
        }
    }
    std::set<std::string> headFiles2;
    int lineCount2 = 0;
    for(auto it = headFiles.begin(); it != headFiles.end(); ) {
        std::string fullPath = mypath.ToStdString() + *it;
        if(FindHeadFilesInCpp(fullPath, headFiles2, lineCount2)) {
            ++it;
        } else {
            it = headFiles.erase(it);
        }
    }
    for(auto it = headFiles2.begin(); it != headFiles2.end(); ) {
        std::string fullPath = mypath.ToStdString() + *it;
        if(std::filesystem::exists(fullPath)) {
            ++it;
        }
        else {
            it = headFiles2.erase(it);
        }
    }
    headFiles.insert(headFiles2.begin(), headFiles2.end());
    std::string fullPath = mypath.ToStdString() + "FileList.txt";
    std::ofstream fout(fullPath, std::ios::trunc);
    fout << "# This file lists all cpp and h files found in makefile and their dependencies." << std::endl;
    for (const auto& file : cppFiles) {
        fout << file << std::endl;
    }
    for( const auto& file : headFiles) {
        fout << file << std::endl;
    }

    fout << std::endl;
    fout << "# Total " << cppFiles.size() << " cpp files and " << headFiles.size() << " h files found in makefile." << std::endl;
    fout << "# Total " << lineCount << " lines processed in cpp and h files." << std::endl;
    fout << "# The following files are not listed in makefile, you may consider deleting them." << std::endl;
    //检查目录中的不需要的cpp, h文件
    for (const auto& entry : std::filesystem::directory_iterator(mypath.ToStdString())) {
        std::string ext = entry.path().extension().string();
        std::transform(ext.begin(), ext.end(), ext.begin(), ::tolower); // 转为小写
        if (entry.is_regular_file() && (ext == ".cpp" || ext == ".h")) {
            std::string filename = entry.path().filename().string();
            std::transform(filename.begin(), filename.end(), filename.begin(), ::tolower); // 转为小写
            if(cppFiles.find(filename) == cppFiles.end() && headFiles.find(filename) == headFiles.end()) {
                fout << "# " << filename << std::endl; // 前面加#表示不需要的文件
            }
        }
    }
    StaticResult->SetLabel(wxString::Format("Found %d cpp files and %d h files, written to FileList.txt", (int)cppFiles.size(), (int)headFiles.size()));
}

int  FormatCppFile(const std::string& filepath);


int FormatCppFiles(const wxString& mypath, int& replaceCount) {
    int count = 0;
    namespace fs = std::filesystem;
    for (const auto& entry : fs::directory_iterator(mypath.ToStdString())) {
        std::string ext = entry.path().extension().string();
        std::transform(ext.begin(), ext.end(), ext.begin(), ::tolower); // 转为小写
        if (entry.is_regular_file() && (ext == ".cpp" || ext == ".h")) {
            count++;
            replaceCount += FormatCppFile(entry.path().string());
        }
    }
    return count;
}

int  FormatCppFile(const std::string& filepath) {
    int lineNum = 0;
    int replaceCount = 0;
    std::ofstream log("DealCppFiles_Format.log", std::ios::app);
    std::ifstream fileIn(filepath);
    if (!fileIn.is_open()) {
        return 0;
    }
    std::vector<std::string> lines; // 用于保存所有行
    std::string line;
    while (std::getline(fileIn, line)) {
        lineNum++;
        std::string originalLine = line;
        // 去除行尾多余空格
        size_t endpos = line.find_last_not_of(" \t");
        if (endpos != std::string::npos) {
            line = line.substr(0, endpos + 1);
        } else {
            line.clear(); // 全是空格
        }
        // 替换制表符为2个空格
        size_t tabpos = line.find('\t');
        while (tabpos != std::string::npos) {
            line.replace(tabpos, 1, "  ");
            tabpos = line.find('\t', tabpos + 2);
        }
        if(line != originalLine) {
            replaceCount++;
            log << "Formatted in file: " << filepath << " LineNum: " << lineNum << " Line: " << line << std::endl;
        }
        lines.push_back(line); // 保存处理后的行
    }
    fileIn.close();
    //把 {}缩进，改为不缩进
    size_t pos_p =  std::string::npos;
    for(size_t i=0; i < lines.size(); i++) {
        std::string line = lines[i];
        std::string originalLine = line;
        size_t pos = line.find_first_not_of(" \t");
        if(pos != std::string::npos && line[pos] == '{' && pos_p != std::string::npos && pos > pos_p) {
            line = line.substr(pos - pos_p);
            pos_p = pos;
        }
        else if(pos != std::string::npos && line[pos] == '}' && pos_p != std::string::npos && pos == pos_p && pos >= 2) {
            line = line.substr(2);
            pos_p = pos - 2;
        }
        else {
            if(pos != std::string::npos && line[pos] != '/' && line[pos] != '#' && line[pos] != '{') // 注释行不处理
                pos_p = pos;
            else
                pos_p = std::string::npos;
        }
        if(line != originalLine) {
            lines[i] = line;
            replaceCount++;
            log << "Formatted in file: " << filepath << " LineNum: " << (i + 1) << " Line: " << line << std::endl;
        }
    }

    // 写回原文件
    if(replaceCount > 0) {
        std::ofstream fileOut(filepath, std::ios::trunc);
        for (const auto& l : lines) {
            fileOut << l << std::endl;
        }
        fileOut.close();
    }
    return replaceCount;
}


void DealCppFilesDialog::OnFormatClick(wxCommandEvent& event)
{
    StaticResult->SetLabel("Processing...");
    wxString mypath = TextPath->GetValue();
    int replaceCount = 0;
    int count = FormatCppFiles(mypath, replaceCount);
    StaticResult->SetLabel(wxString::Format("Processed %d cpp/h files, Replaced %d lines", count, replaceCount));
}

// Function to convert a string from a source encoding to a destination encoding
bool convert_encoding(const std::string& input, std::string& outStr, const char* from_charset, const char* to_charset) {
    outStr = "";
    iconv_t cd = iconv_open(to_charset, from_charset);
    if (cd == (iconv_t)-1) {
        perror("iconv_open failed");
        return false;
        //throw std::runtime_error("iconv_open failed");
    }

    // Allocate output buffer (adjust size based on expected expansion)
    size_t input_size = input.length();
    // UTF-8 might need up to 4 bytes per input character if the source is single-byte
    size_t output_size = input_size * 4 + 1; 
    char* output_buffer = new char[output_size];
    char* output_ptr = output_buffer;
    size_t remaining_output_size = output_size;

    // iconv uses char** for the input buffer pointer
    char* input_ptr = const_cast<char*>(input.c_str());
    size_t remaining_input_size = input_size;

    size_t result = iconv(cd, &input_ptr, &remaining_input_size, &output_ptr, &remaining_output_size);
    if (result == (size_t)-1) {
        perror("iconv failed");
        iconv_close(cd);
        delete[] output_buffer;
        return false;
        //throw std::runtime_error("iconv failed");
    }

    // Null-terminate the output string
    *output_ptr = '\0';

    outStr = output_buffer;
    delete[] output_buffer;
    iconv_close(cd);

    return true;
}


void DealCppFilesDialog::OnExploreClick(wxCommandEvent& event)
{
    wxDirDialog dialog(this, L"请选择一个文件夹");
    if (dialog.ShowModal() == wxID_OK)
    {
        wxString dirPath = dialog.GetPath();
        TextPath->SetValue(dirPath);
    }
}

void DealCppFilesDialog::OnDealRcFile(wxCommandEvent& event)
{
    namespace fs = std::filesystem;
    std::vector<std::string> rcfiles;
    wxString mypath = TextPath->GetValue();
    for (const auto& entry : fs::directory_iterator(mypath.ToStdWstring())) {
        std::string ext = entry.path().extension().string();
        std::transform(ext.begin(), ext.end(), ext.begin(), ::tolower); // 转为小写
        if (entry.is_regular_file() && (ext == ".rc")) {
            rcfiles.push_back(entry.path().string());
        }
    }
    std::map<std::string, std::string> resIds;
    for(auto& file:rcfiles)
    {
        std::cout << file << std::endl;
        std::ifstream fileIn(file);
        std::string line;
        while(std::getline(fileIn, line))
        {
            std::stringstream ss(line);
            std::string word;
            std::vector<std::string> words;
            while(std::getline(ss, word, ' '))
                words.push_back(word);
            if(words.size() == 3 && (words[1] == "BITMAP" || words[1] == "ICON" || words[1] == "CURSOR"))
            {
                resIds.insert({words[0], words[2]});
            }
        }
    }
    int fileCount = 0, totalLines = 0;
    for (const auto& entry : fs::directory_iterator(mypath.ToStdWstring())) {
        std::string ext = entry.path().extension().string();
        std::transform(ext.begin(), ext.end(), ext.begin(), ::tolower); // 转为小写
        if (entry.is_regular_file() && (ext == ".cpp")) {
            std::ifstream fileIn(entry.path().string());
            std::string line;
            std::vector<std::string> lines;
            int count = 0;
            while(std::getline(fileIn, line))
            {
                for(auto& key: resIds)
                {
                    std::regex exp("\"" + key.first + "\"");
                    std::smatch match;
                    if(std::regex_search(line, match, exp))
                    {
                        size_t pos = match.position(0);
                        size_t len = key.first.length() + 2;
                        line.replace(pos, len, key.second);
                        std::cout << line << std::endl;
                        count++;
                        totalLines++;
                        break;
                    }
                }
                lines.push_back(line);
            }
            fileIn.close();  
            if(count > 0)
            {
                std::ofstream fileOut(entry.path().string(), std::ios::trunc);
                for (const auto& l : lines) {
                    fileOut << l << std::endl;
                }
                fileOut.close();
                fileCount++;
            }
        }
    }
    StaticResult->SetLabel(wxString::Format(L"修改了 %d 个文件，%d 行", fileCount, totalLines));
}
