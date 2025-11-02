/*************************************************************************
* 
*   版权所有(C) 天津凯发电气股份有限公司(KeyVia).
* 
*************************************************************************/

/*************************************************************************
* 
*   文件名称：
*			kTrans.h
* 
*   软件模块：多语言翻译功能调用接口，封装CTranslator的功能
*				用户不必关心CTranslator， 只关心该文件提供的几个接口即可
* 
*	描述
* 
* 
* 
*   函数 TR_Load(const char* pbuf, DWORD dwFileLength)  装置译文数据
*		const char* Outtr(const char* pzSrc, const char* pzContext)  得到其他分组内的翻译字符串
*		IMPLEMENT_HMI_TR INPLEMENT_HMI_TR 需要在类中配对使用的宏， tr的一个扩展功能
*		QT_TRANSLATE_NOOP(scope,x) 定义需要翻译的字符串数组时使用
*	修改历史
* 
*		修改人		修改日期		修改内容
* 
*		kangqian	2010-7-1		初始创建
* 
*************************************************************************/

#ifndef __kTrans_H
#define __kTrans_H
#include "Translator.h"

extern CTranslator g_Trans;

//发送消息
#define WM_REALDATA		WM_USER + 1001//操作消息

//密码权限
#define		SUPER_LEVEL		1
#define		ADMIN_LEVEL		2
#define		NORMAL_LEVEL	3

//定义需要翻译的字符串数组时使用 ， scope是分组
//#define QT_TRANSLATE_NOOP(scope,x)    x

//定义需要翻译的字符串数组时使用，如果在类成员函数范围内使用，分组是类名
//否则分组是默认分组"default"
//#define QT_TR_NOOP(x) x

#define MULTILANG_PREVIEW_SIZE  (sizeof(THashFileHead)+sizeof(TCommonFileHeadTrans))

WORD g_CalCheckSum(const BYTE *pBuf,DWORD nLen);
LONG g_CheckFile(const BYTE* pFileBuf);

/****************************************************************************************
 * 功能描述: 预览译文名称
 * 参数说明: 
 *			-[in] const char* pbuf  传入译文头指针
 *			-[out] const char* pszTitle 返回的译文名称字符串,至少14个字节的空间
 * 返回代码: 0 成功 其他失败
 * 其它: 要得到某个译文文件的名称，首先从译文文件读取MULTILANG_PREVIEW_SIZE大小的数据
 *		到pbuf， 之后调用TR_PerviewLenangTitle， 返回的译文名称保存在pszTitle中
 *****************************************************************************************/
LONG TR_PerviewLenangTitle(const char* pbuf,  char* pszTitle);


/****************************************************************************************
 * 功能描述: 得到当前装载的译文的标题
 * 参数说明: -[out] const char* pszTitle 返回的译文名称字符串,至少14个字节的空间
 * 返回代码: 0 成功 其他失败
 * 其它: 调用过TR_Load以后才可以调用该函数返回装载的译文的标题
 *****************************************************************************************/
LONG TR_GetCurLangTitle( char* pszTitle);

/****************************************************************************************
 * 功能描述: 得到其他分组的翻译字符串
 * 参数说明: 
 *			- const char* pzSrc 源字符串
 *			- const char* pzContext 源字符串上下文
 * 返回代码: 返回值是译文字符串
 * 其它: 
 *****************************************************************************************/
const char* Outtr(const char* pzSrc, const char* pzContext);

bool TR_UnLoad(const BYTE* pbuf, DWORD dwFileLength);
/****************************************************************************************
 * 功能描述: 装载译文数据 
 * 注意：在调用该函数之前需要 先调用系统的读文件函数把译文数据从翻译文件读取到pbuf中，文件长度保存到dwFileLength
 * 参数说明: pbuf和dwFileLength都是输入参数， 调用函数前要正确初始化
 *			- const char* pbuf 传入指向保存了翻译数据的指针
 *			- DWORD dwFileLength 传入译文数据的长度
 * 返回代码: 
 * 其它: 
 *****************************************************************************************/
LONG TR_Load(const BYTE* pbuf, DWORD dwFileLength);

//下面的两个宏IMPLEMENT_HMI_TR  DECLARE_HMI_TR  给类增加类成员函数tr(const char* pzSrc)
//在有大量需要翻译的字符串的类里使用这两个宏
//可以调用 tr(const char* pzSrc) 而不是tr(const char* pzSrc, const char* pzContext)，来减少工作量和出错机会
/****************************************************************************************
 * 功能描述: 类成员函数tr(const char* pzSrc)定义 
 * 参数说明: 
 *			- const char* pzSrc 源字符串
 *			- const char* pzContext 源字符串上下文
 * 返回代码: 返回值是译文字符串
 * 其它:  ClassName 是类名  IMPLEMENT_HMI_TR(ClassName)  宏在类的.cpp文件中使用
 *		  作用是生成类成员函数tr(const char* pzSrc)的实现代码，要和DECLARE_HMI_TR配合使用
 *****************************************************************************************/
#define IMPLEMENT_HMI_TR(ClassName) \
    const char* ClassName::tr(const char* pzSrc,const char* pzComment)\
{	int nResult; \
	return g_Trans.GetTrString(#ClassName,pzSrc, pzComment, nResult);\
} \
//应该是IMPLEMENT_HMI_TR，拼写错误， 为了原来的程序正常运行， 仍保留该定义 
#define INPLEMENT_HMI_TR(ClassName) \
    const char* ClassName::tr(const char* pzSrc,const char* pzComment)\
{	int nResult; \
	if (pszSrc[0] == '\0') \
	{ \
		return pszSrc; \
	} \
	return g_Trans.GetTrString(#ClassName,pzSrc, pzComment, nResult);\
} \

/****************************************************************************************
 * 功能描述: 类成员函数tr(const char* pzSrc)声明
 * 参数说明: 
 *			- const char* pzSrc 源字符串
 *			- const char* pzComment 注释， 如果在同一上下文内源字符串相同的两个字符串希望有不同的译文，
										   则通过不同的pzComment来区分，（否则不用该参数)
 *			
 * 返回代码: 返回值是译文字符串
 * 其它: DECLARE_HMI_TR() 宏在类的.h文件中类定义中调用，
 *   作用是给该类定义一个类成员函数 tr(const char* pzSrc), 需要和IMPLEMENT_HMI_TR配合使用
 *****************************************************************************************/
#define DECLARE_HMI_TR() \
	static const char* tr(const char* pzSrc, const char* pzComment=NULL);\


//@const char* TR_GetSETName(WORD wIndex);
//@const char* TR_GetSysSETName(WORD wIndex);
//@const char* TR_GetREName(WORD wIndex);
//@const char* TR_GetTCName(WORD wIndex);
//@const char* TR_GetCFGName(WORD wIndex);
//@const char* TR_GetSWName(WORD wIndex);


/**********************/
#endif /* __kTrans_H */
