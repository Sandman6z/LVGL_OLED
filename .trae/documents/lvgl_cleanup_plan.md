# LVGL 清理计划 - 只保留MCU适配相关代码

## 任务概述
清理LVGL源码，删除不必要的文件和目录，只保留与MCU适配相关的核心代码。

## 清理任务列表

### [x] 任务1: 删除演示和文档目录
- **Priority**: P0
- **Depends On**: None
- **Description**:
  - 删除与演示和文档相关的目录，这些目录包含示例代码和文档，对MCU适配不是必需的
- **Success Criteria**:
  - 以下目录被成功删除：
    - lvgl-9.5.0/.devcontainer/
    - lvgl-9.5.0/.github/
    - lvgl-9.5.0/demos/
    - lvgl-9.5.0/docs/
    - lvgl-9.5.0/examples/
    - lvgl-9.5.0/scripts/
- **Test Requirements**:
  - `programmatic` TR-1.1: 目录不存在
  - `human-judgement` TR-1.2: 目录结构清晰，无冗余文档和示例

### [x] 任务2: 删除测试相关目录
- **Priority**: P0
- **Depends On**: None
- **Description**:
  - 删除测试相关目录，这些目录包含测试代码和测试资源，对MCU适配不是必需的
- **Success Criteria**:
  - 以下目录被成功删除：
    - lvgl-9.5.0/tests/
- **Test Requirements**:
  - `programmatic` TR-2.1: 目录不存在
  - `human-judgement` TR-2.2: 无测试相关文件

### [x] 任务3: 清理驱动目录
- **Priority**: P0
- **Depends On**: None
- **Description**:
  - 只保留基本的驱动框架，删除特定平台的驱动
- **Success Criteria**:
  - 以下目录/文件被成功删除：
    - lvgl-9.5.0/src/drivers/evdev/
    - lvgl-9.5.0/src/drivers/qnx/
    - lvgl-9.5.0/src/drivers/sdl/
    - lvgl-9.5.0/src/drivers/uefi/
    - lvgl-9.5.0/src/drivers/x11/
- **Test Requirements**:
  - `programmatic` TR-3.1: 目录不存在
  - `human-judgement` TR-3.2: 只保留基本驱动文件

### [x] 任务4: 清理库文件目录
- **Priority**: P0
- **Depends On**: None
- **Description**:
  - 删除不必要的库文件，只保留核心功能所需的最小库
- **Success Criteria**:
  - 以下目录被成功删除：
    - lvgl-9.5.0/src/libs/FT800-FT813/
    - lvgl-9.5.0/src/libs/barcode/
    - lvgl-9.5.0/src/libs/bmp/
    - lvgl-9.5.0/src/libs/ffmpeg/
    - lvgl-9.5.0/src/libs/freetype/
    - lvgl-9.5.0/src/libs/frogfs/
    - lvgl-9.5.0/src/libs/fsdrv/
    - lvgl-9.5.0/src/libs/gif/
    - lvgl-9.5.0/src/libs/libpng/
    - lvgl-9.5.0/src/libs/lodepng/
    - lvgl-9.5.0/src/libs/lz4/
    - lvgl-9.5.0/src/libs/nanovg/
    - lvgl-9.5.0/src/libs/qrcode/
    - lvgl-9.5.0/src/libs/rle/
    - lvgl-9.5.0/src/libs/svg/
    - lvgl-9.5.0/src/libs/thorvg/
    - lvgl-9.5.0/src/libs/tjpgd/
- **Test Requirements**:
  - `programmatic` TR-4.1: 目录不存在
  - `human-judgement` TR-4.2: 只保留必要的核心库文件

### [x] 任务5: 清理绘制后端
- **Priority**: P1
- **Depends On**: None
- **Description**:
  - 只保留软件渲染后端，删除其他特定硬件的渲染后端
- **Success Criteria**:
  - 以下目录/文件被成功删除：
    - lvgl-9.5.0/src/draw/eve/
    - lvgl-9.5.0/src/draw/sdl/
- **Test Requirements**:
  - `programmatic` TR-5.1: 目录不存在
  - `human-judgement` TR-5.2: 只保留软件渲染后端

### [x] 任务6: 清理操作系统抽象层
- **Priority**: P1
- **Depends On**: None
- **Description**:
  - 只保留基本的操作系统抽象层，删除特定平台的实现
- **Success Criteria**:
  - 保留 lv_os_none.c/h，删除其他平台特定的实现
- **Test Requirements**:
  - `programmatic` TR-6.1: 只保留 lv_os_none.c/h
  - `human-judgement` TR-6.2: 操作系统抽象层简洁明了

### [x] 任务7: 验证清理后的代码编译
- **Priority**: P1
- **Depends On**: 任务1-6
- **Description**:
  - 验证清理后的LVGL代码是否可以在CubeIDE中正常编译
- **Success Criteria**:
  - 代码编译成功，无错误
- **Test Requirements**:
  - `programmatic` TR-7.1: CubeIDE编译无错误
  - `human-judgement` TR-7.2: 编译过程顺利，无警告

## 保留的核心文件

### 核心目录：
- lvgl-9.5.0/src/core/ - 核心功能
- lvgl-9.5.0/src/display/ - 显示相关
- lvgl-9.5.0/src/draw/sw/ - 软件渲染
- lvgl-9.5.0/src/font/ - 字体相关
- lvgl-9.5.0/src/indev/ - 输入设备相关
- lvgl-9.5.0/src/layouts/ - 布局相关
- lvgl-9.5.0/src/misc/ - 杂项工具
- lvgl-9.5.0/src/stdlib/ - 标准库
- lvgl-9.5.0/src/themes/ - 主题
- lvgl-9.5.0/src/tick/ - 时钟相关
- lvgl-9.5.0/src/widgets/ - 控件

### 关键文件：
- lvgl-9.5.0/lv_conf_template.h - 配置模板
- lvgl-9.5.0/lvgl.h - 主头文件
- lvgl-9.5.0/src/lv_init.c - 初始化文件

## 注意事项
- 清理过程中确保保留核心功能文件
- 验证每次删除后代码是否仍然可以正常编译
- 如有必要，可根据具体MCU平台添加相应的驱动文件