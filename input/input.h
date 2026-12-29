#ifndef INPUT_H
#define INPUT_H

#include "publib.h"
#include "ui_config.h"

// ============================================================================
// 五子棋 3.0 —— EasyX 图形交互与事件处理接口模板
// 与 main/ 约定统一的动作枚举和结构，避免联调阶段接口冲突。
// ============================================================================

enum UIActionType {
    ACTION_NONE = 0,     // 无有效操作 / 忽略的点击
    ACTION_PLACE,        // 在棋盘 (row, col) 落子
    ACTION_UNDO,         // 执行悔棋，回到 target_step
    ACTION_STEP_DEC,     // 减少目标悔棋步数 (-)
    ACTION_STEP_INC,     // 增加目标悔棋步数 (+)
    ACTION_RESTART,      // 重新开始对局
    ACTION_QUIT          // 退出程序（按钮或窗口关闭）
};

struct UIAction {
    UIActionType type;
    int row;             // 仅 ACTION_PLACE 时有效，范围 [0, SIZE - 1]
    int col;             // 仅 ACTION_PLACE 时有效，范围 [0, SIZE - 1]
    int target_step;     // 仅 ACTION_UNDO 时有效，范围 [1, current_step]
};

// 将鼠标像素坐标 (px, py) 换算为 9x9 棋盘下标 (row, col)。
// 若点击落在棋盘有效区域内且距离最近交叉点不超过 CLICK_TOLERANCE，返回 1；否则返回 0。
int input_pixel_to_board(int px, int py, int *row, int *col);

// 非阻塞读取一次 EasyX 输入消息并映射为 UIAction（无消息时返回 ACTION_NONE）。
UIAction input_poll_action(int current_step, int target_step);

// 阻塞等待一次 EasyX 输入消息并映射为 UIAction。
UIAction input_wait_action(int current_step, int target_step);

// 获取当前鼠标悬停的合法棋盘交叉点（拓展项，用于落子预览）。
// 返回 1 表示悬停在有效交叉点上，否则返回 0。
int input_get_hover(int *row, int *col);

#endif // INPUT_H
