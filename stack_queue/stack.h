/**
 * 栈头文件
 * 描述：定义基于动态数组实现的栈的数据结构和操作接口
 * 作者：巫伟鑫
 * 日期：2024-03-20
 */

#ifndef STACK_H
#define STACK_H

#include <stdbool.h>

/* ==================== 数据结构定义 ==================== */

/**
 * 栈结构体
 * 使用动态数组实现，支持自动扩容
 */
typedef struct Stack {
    int *data;      // 数据存储数组
    int top;        // 栈顶索引（-1 表示空栈）
    int capacity;   // 栈的容量
} Stack;

/* ==================== 函数接口声明 ==================== */

/**
 * 创建一个新的栈
 * @param initial_capacity 初始容量
 * @return 返回指向新栈的指针，创建失败返回 NULL
 */
Stack *stack_create(int initial_capacity);

/**
 * 入栈操作
 * 将元素压入栈顶
 * @param stack 目标栈
 * @param value 要入栈的元素
 * @return 入栈成功返回 true，失败返回 false
 */
bool stack_push(Stack *stack, int value);

/**
 * 出栈操作
 * 弹出栈顶元素
 * @param stack 目标栈
 * @param value 输出参数，存储弹出的元素
 * @return 出栈成功返回 true，失败返回 false
 */
bool stack_pop(Stack *stack, int *value);

/**
 * 查看栈顶元素
 * 不弹出，仅获取栈顶元素的值
 * @param stack 目标栈
 * @param value 输出参数，存储栈顶元素
 * @return 成功返回 true，失败返回 false
 */
bool stack_peek(Stack *stack, int *value);

/**
 * 判断栈是否为空
 * @param stack 目标栈
 * @return 空返回 true，非空返回 false
 */
bool stack_is_empty(Stack *stack);

/**
 * 获取栈的大小（元素数量）
 * @param stack 目标栈
 * @return 栈的元素数量
 */
int stack_size(Stack *stack);

/**
 * 获取栈的容量
 * @param stack 目标栈
 * @return 栈的容量
 */
int stack_capacity(Stack *stack);

/**
 * 清空栈
 * 不移除内存，仅重置栈顶索引
 * @param stack 目标栈
 */
void stack_clear(Stack *stack);

/**
 * 销毁栈
 * 释放所有内存
 * @param stack 栈指针的地址
 */
void stack_destroy(Stack **stack);

/**
 * 打印栈中所有元素
 * @param stack 目标栈
 */
void stack_print(Stack *stack);

#endif /* STACK_H */
