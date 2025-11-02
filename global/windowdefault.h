#ifndef WINDOWDEFAULT_H
#define WINDOWDEFAULT_H

typedef unsigned char   BYTE;
typedef unsigned long   DWORD;
typedef unsigned short  WORD;
typedef signed char     SBYTE;
typedef signed long     SDWORD;
typedef signed short    SWORD;
typedef long            LONG;

typedef void  *            PTR;

#ifdef FALSE
#undef FALSE
#endif
#ifdef TRUE
#undef TRUE
#endif
#define FALSE false
#define TRUE true
#ifdef NULL
#undef NULL
#endif
#define NULL 0

#ifdef MAKEWORD
#undef MAKEWORD
#endif
#ifdef MAKEDWORD
#undef MAKEDWORD
#endif
#ifdef MAKELONG
#undef MAKELONG
#endif

#define MAKEWORD(a, b)      ((WORD)(((BYTE)((DWORD)(a) & 0xff)) | ((WORD)((BYTE)((DWORD)(b) & 0xff))) << 8))
#define MAKEDWORD(a, b)      ((DWORD)(((WORD)((DWORD)(a) & 0xffff)) | ((DWORD)((WORD)((DWORD)(b) & 0xffff))) << 16))
#define MAKELONG(a, b)       ((long)(((unsigned )(a)) | ((unsigned int)((unsigned )(b))) << 16))
#define MAKELONGLONG(a, b)   ((long long)(((long )(a)) | ((long long)((long )(b))) << 32))

#ifdef LOWORD
#undef LOWORD
#endif
#ifdef HIWORD
#undef HIWORD
#endif
#ifdef LOBYTE
#undef LOBYTE
#endif
#ifdef HIBYTE
#undef HIBYTE
#endif
#define LOWORD(l)           ((WORD)((DWORD)(l) & 0xffff))
#define HIWORD(l)           ((WORD)((DWORD)(l) >> 16))
#define LOBYTE(w)           ((BYTE)((DWORD)(w) & 0xff))
#define HIBYTE(w)           ((BYTE)((DWORD)(w) >> 8))

enum TLanguageType
{
    EN,
    CN
};
//用户类型
enum TUserClass
{
    NoLoginUser,
    GucessUser,
    AdvancedUser,
    AdministratorUser,
};
enum ScreenROT
{
    ROT0 = 0,             //不旋转
    ROT90,                //旋转90
    ROT180,               //旋转180
    ROT270,               //旋转270
};
//控件结构类型
enum KeyviaObjectType
{
    DIALOG = 0,              //本窗口
    PARENT,                  //父窗口
    BOTTOMBTN,               //底部按钮类
    BTN,                     //普通按钮类
    KEYVIAMENUITEM,          //导航界面按钮类
    KEYVIATABLEWIDGET = 5,   //列表类
    KEYVIATABLEWIDGETITEM,   //列表单元类
    KEYVIACOMBOBOX,          //下拉列表类
};
//列表单元的类型
enum TableItemType
{
    ITEMTYPE_STRING = 0,
    ITEMTYPE_COMBOBOX,
    ITEMTYPE_PUSHBUTTON,
    ITEMTYPE_LINEEDIT,
    ITEMTYPE_LABEL
};
//AI列表的列类型
enum TableAIColumnType
{
    AI_TABLE_INDEX = 0, //行号
    AI_TABLE_Name,      //名字
    AI_TABLE_Abbr,      //简称
    AI_TABLE_Value,     //ai数值
    AI_TABLE_Unit,      //单位
    AI_TABLE_Number     //该列表示ai在规约中的位数
};
//BI列表的列类型
enum TableBIColumnType
{
    BI_TABLE_INDEX = 0, //在界面中的行号
    BI_TABLE_Name,      //名字
    BI_TABLE_State = 4,     //bi状态
    BI_TABLE_Number = 6     //该列表示bi在规约中的位数
};
//CommomSET列表的列类型
enum TableComSETColumnType
{
    COMSET_INDEX = 0,   //行号
    COMSET_Name,        //名字
    COMSET_Abbr,        //简称
    COMSET_Value,       //数值
    COMSET_Unit,        //单位
    COMSET_Limit,       //数值范围
    COMSET_Number       //该列表示ai在规约中的位数
};

//读取xml支持的widget数据结构类型
enum DataClassType
{
    COMMONWIDGETTYPE = 0,  //通用界面
    MENUSWIDGETTYPE,       //导航界面
    OTHERWIDGETTYPE,       //其他界面
    MAINWIREFRAMETTYPE,    //主接线图框架
    SCREENTYPE,            //窗口属性，主要供main.cpp使用
    GLOBALDATATYPE,        //全局参数结构

    REPORTWIDGETTYPE,       //事项报告界面


    ANALOGINPUTWIDGETTYPE,
    ANALOGOUTPUTWIDGETTYPE,
    PARAMWIDGETTYPE,
    COMMUNITYWIDGETTYPE,
    TESTWIDGETTYPE,
    PASSWORDWIDGETTYPE,
    LANGUAGEWIDGETTYPE,
    TIMEWIDGETTYPE,
    DEVICESTATUSWIDGETTYPE,
    MAINWIREWIDGETTYPE,
    FILETRANSLATEWIDGETTYPE,
    ABOUTWIDGETTYPE,
    LANGUAGETYPE,
    HELPBUTTONTYPE,
    TYPENUMBER             //记录数据类型的种类

};

//通信方式
enum TCommunicationType {
      NetConnect,
      SerialConnect
};

//通信方式
enum MiminQuickKey {
    F1_KEY_KEYVIA,
    F2_KEY_KEYVIA,
    F3_KEY_KEYVIA,
    F4_KEY_KEYVIA,
    No_KEY_KEYVIA
};

#endif // WINDOWDEFAULT_H
