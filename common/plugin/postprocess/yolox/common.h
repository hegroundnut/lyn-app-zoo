/**
 *@file typeConv.h
 *@author lynxi
 *@version v1.0
 *@date 2022-11-11
 *@par Copyright:
 *© 2022 北京灵汐科技有限公司 版权所有。
 * 注意：以下内容均为北京灵汐科技有限公司原创，未经本公司允许，不得转载，否则将视为侵权；对于不遵守此声明或者其他违法使用以下内容者，本公司依法保留追究权。\n
 *© 2022 Lynxi Technologies Co., Ltd. All rights reserved.
 * NOTICE: All information contained here is, and remains the property of Lynxi.
 *This file can not be copied or distributed without the permission of Lynxi
 *Technologies Co., Ltd.
 *@brief yolox插件公共接口
 */

#ifndef __YOLOX_PLUGIN_COMMON_H_
#define __YOLOX_PLUGIN_COMMON_H_

#include <string>
#include <vector>
#include "yolox_post_process.h"

namespace COMMON {

//使用labelList来赋值so使用的class_names和class_num
void generateClassNameAndNum(LabelList labelList,
                             std::vector<std::string>& class_names,
                             int& class_num);
}  // namespace COMMON

#endif
