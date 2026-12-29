#ifndef UI_CONFIG_H
#define UI_CONFIG_H

#include "publib.h"

// ============================================================================
// 五子棋 3.0 —— 公共界面布局与视觉参数模板
// 供 display/（渲染）与 input/（鼠标点击判定）共同引用，确保坐标完全一致。
// ============================================================================

// ---------- 窗口与分区尺寸 ----------
constexpr int WINDOW_WIDTH      = 960;
constexpr int WINDOW_HEIGHT     = 680;
constexpr int BOARD_PANEL_WIDTH = 660;                   // 左侧棋盘木质区宽度
constexpr int SIDEBAR_X         = BOARD_PANEL_WIDTH;     // 右侧操作栏起点 X
constexpr int SIDEBAR_WIDTH     = WINDOW_WIDTH - SIDEBAR_X;

// ---------- 9x9 棋盘几何参数（8x8 格，共 9x9 交叉点） ----------
constexpr int BOARD_MARGIN_X  = 66;                      // 第 0 列棋盘线 X 坐标
constexpr int BOARD_MARGIN_Y  = 76;                      // 第 0 行棋盘线 Y 坐标
constexpr int CELL_SIZE       = 66;                      // 相邻棋盘线间距
constexpr int BOARD_SPAN      = (SIZE - 1) * CELL_SIZE;  // 棋盘网格总跨度 (528)
constexpr int BOARD_RIGHT_X   = BOARD_MARGIN_X + BOARD_SPAN;
constexpr int BOARD_BOTTOM_Y  = BOARD_MARGIN_Y + BOARD_SPAN;
constexpr int PIECE_RADIUS    = 26;                      // 棋子绘制半径
constexpr int STAR_RADIUS     = 4;                       // 星位/天元圆点半径
constexpr int LAST_DOT_RADIUS = 5;                       // 最后一手高亮圆点半径
constexpr int CLICK_TOLERANCE = 24;                      // 鼠标落子交叉点容错半径

// ---------- 矩形区域结构体与命中判定 ----------
struct UIRect {
    int left;
    int top;
    int right;
    int bottom;
};

inline bool ui_point_in_rect(int x, int y, const UIRect& rect) {
    return x >= rect.left && x <= rect.right &&
           y >= rect.top  && y <= rect.bottom;
}

// ---------- 右侧栏控件矩形（绘图与点击判定共享） ----------
constexpr UIRect CARD_STATUS  = { 690, 128, 930, 232 };  // 当前颜色 / 当前步数卡片
constexpr UIRect BTN_UNDO     = { 690, 312, 930, 368 };  // “悔棋”按钮
constexpr UIRect BTN_STEP_DEC = { 766, 396, 802, 434 };  // “回到第 X 步”减少按钮 (-)
constexpr UIRect BOX_STEP_NUM = { 802, 396, 858, 434 };  // “回到第 X 步”数字框 (X)
constexpr UIRect BTN_STEP_INC = { 858, 396, 894, 434 };  // “回到第 X 步”增加按钮 (+)
constexpr UIRect BTN_RESTART  = { 690, 502, 930, 554 };  // “重新开始”按钮
constexpr UIRect BTN_QUIT     = { 690, 570, 930, 622 };  // “退出游戏”按钮

// ---------- 配色方案（参考五子棋界面效果图，可由视觉规范微调） ----------
#define UI_COLOR_BOARD_BG        RGB(232, 157, 95)   // 棋盘暖木底色
#define UI_COLOR_BOARD_BORDER    RGB(178, 108, 52)   // 棋盘外框深木色
#define UI_COLOR_GRID_LINE       RGB(72,  46,  24)   // 棋盘网格线颜色
#define UI_COLOR_SIDEBAR_BG      RGB(205, 239, 210)  // 右侧栏清新浅绿色
#define UI_COLOR_CARD_BG         RGB(252, 253, 251)  // 状态卡片底色
#define UI_COLOR_TEXT_DARK       RGB(38,  42,  45)   // 主文字深灰黑
#define UI_COLOR_TEXT_MUTED      RGB(92,  101, 108)  // 次要文字灰
#define UI_COLOR_BTN_UNDO        RGB(224, 146, 62)   // 悔棋按钮常态
#define UI_COLOR_BTN_UNDO_HOVER  RGB(208, 130, 48)   // 悔棋按钮悬停
#define UI_COLOR_BTN_LIGHT       RGB(246, 249, 246)  // 常规浅色按钮常态
#define UI_COLOR_BTN_LIGHT_HOVER RGB(230, 238, 232)  // 常规浅色按钮悬停
#define UI_COLOR_BTN_BORDER      RGB(184, 200, 188)  // 按钮边框
#define UI_COLOR_LAST_MARK       RGB(230, 57,  70)   // 最后一手高亮红点
#define UI_COLOR_HOVER_RING      RGB(60,  40,  20)   // 悬停预览虚线圈

// ---------- 字体约定 ----------
constexpr const char* UI_FONT_NAME = "Microsoft YaHei";

#endif // UI_CONFIG_H
