#include "c_func.h"
#include <stdio.h>
 
void Cfunc()
{
	printf("rust调用C++\n");    // 注意：C调用C++接口时，接口实现不能使用C++独有的特性
}