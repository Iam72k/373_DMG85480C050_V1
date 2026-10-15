#include "lang.h"
#include "param.h"

#define K_LANG      20      /* 中英文切换：1 中文 2 英文（3、4 预留） */

u8 ui_lang(void)
{
	s32 k = param_get(K_LANG);

	if (k < 1 || k > LANG_AVAILABLE)
		return LANG_ZH;
	return (u8)(k - 1);
}
