/**
 * 栈实现文件
 * 描述：基于动态数组的栈的具体实现，支持自动扩容
 * 作者：巫伟鑫
 * 日期：2024-03-20
 */

#include "stack.h"
#include <stdio.h>
#include <stdlib.h>

/* ==================== 内部函数声明 ==================== */

/**
 * 栈扩容函数
 * 当栈满时，将容量扩大为原来的 2 倍
 * @param stack 目标栈
 * @return 扩容成功返回 true，失败返回 false
 */
static bool stack_resize(Stack *stack);

/* ==================== 函数实现 ==================== */

/**
 * 创建一个新的栈
 * 分配栈结构和数据数组的内存
 * @param initial_capacity 初始容量
 * @return 返回指向新栈的指针，创建失败返回 NULL
 */
Stack *stack_create(int initial_capacity) {
    // 校验初始容量
    if (initial_capacity <= 0) {
        initial_capacity = 10;  // 默认容量为 10
    }

    // 分配栈结构体内存
    Stack *stack = (Stack *)malloc(sizeof(Stack));
    if (stack == NULL) {
        printf("[错误] 内存分配失败，无法创建栈\n");
        return NULL;
    }

    // 分配数据数组内存
    stack->data = (int *)malloc(sizeof(int) * initial_capacity);
    if (stack->data == NULL) {
        printf("[错误] 内存分配失败，无法创建数据数组\n");
        free(stack);
        return NULL;
    }

    // 初始化栈状态
    stack->top = -1;           // 空栈，栈顶索引为 -1
    stack->capacity = initial_capacity;

    return stack;
}

/**
 * 入栈操作
 * 将元素压入栈顶，栈满时自动扩容
 * @param stack 目标栈
 * @param value 要入栈的元素
 * @return 入栈成功返回 true，失败返回 false
 */
bool stack_push(Stack *stack, int value) {
    // 参数校验
    if (stack == NULL) {
        printf("[错误] 栈指针为空\n");
        return false;
    }

    // 检查是否需要扩容
    if (stack->top == stack->capacity - 1) {
        if (!stack_resize(stack)) {
            return false;
        }
    }

    // 元素入栈
    stack->top++;
    stack->data[stack->top] = value;

    return true;
}

/**
 * 出栈操作
 * 弹出栈顶元素并返回其值
 * @param stack 目标栈
 * @param value 输出参数，存储弹出的元素
 * @return 出栈成功返回 true，失败返回 false
 */
bool stack_pop(Stack *stack, int *value) {
    // 参数校验
    if (stack == NULL) {
        printf("[错误] 栈指针为空\n");
        return false;
    }

    // 检查栈是否为空
    if (stack->top == -1) {
        printf("[错误] 栈为空，无法出栈\n");
        return false;
    }

    // 弹出栈顶元素
    if (value != NULL) {
        *value = stack->data[stack->top];
    }
    stack->top--;

    return true;
}

/**
 * 查看栈顶元素
 * 不修改栈的状态，仅获取栈顶元素的值
 * @param stack 目标栈
 * @param value 输出参数，存储栈顶元素
 * @return 成功返回 true，失败返回 false
 */
bool stack_peek(Stack *stack, int *value) {
    // 参数校验
    if (stack == NULL) {
        printf("[错误] 栈指针为空\n");
        return false;
    }

    // 检查栈是否为空
    if (stack->top == -1) {
        printf("[错误] 栈为空，无法查看栈顶\n");
        return false;
    }

    // 获取栈顶元素
    if (value != NULL) {
        *value = stack->data[stack->top];
    }

    return true;
}

/**
 * 判断栈是否为空
 * @param stack 目标栈
 * @return 空返回 true，非空返回 false
 */
bool stack_is_empty(Stack *stack) {
    if (stack == NULL) {
        return true;
    }
    return stack->top == -1;
}

/**
 * 获取栈的大小（元素数量）
 * @param stack 目标栈
 * @return 栈的元素数量
 */
int stack_size(Stack *stack) {
    if (stack == NULL) {
        return 0;
    }
    return stack->top + 1;
}

/**
 * 获取栈的容量
 * @param stack 目标栈
 * @return 栈的容量
 */
int stack_capacity(Stack *stack) {
    if (stack == NULL) {
        return 0;
    }
    return stack->capacity;
}

/**
 * 清空栈
 * 仅重置栈顶索引，不释放内存
 * @param stack 目标栈
 */
void stack_clear(Stack *stack) {
    if (stack == NULL) {
        return;
    }
    stack->top = -1;
}

/**
 * 销毁栈
 * 释放数据数组和栈结构体的内存
 * @param stack 栈指针的地址
 */
void stack_destroy(Stack **stack) {
    if (stack == NULL || *stack == NULL) {
        return;
    }

    // 释放数据数组
    if ((*stack)->data != NULL) {
        free((*stack)->data);
        (*stack)->data = NULL;
    }

    // 释放栈结构体
    free(*stack);
    *stack = NULL;
}

/**
 * 打印栈中所有元素
 * 从栈底到栈顶依次打印
 * @param stack 目标栈
 */
void stack_print(Stack *stack) {
    if (stack == NULL) {
        printf("[栈不存在]\n");
        return;
    }

    if (stack->top == -1) {
        printf("[空栈]\n");
        return;
    }

    printf("栈内容（共 %d 个元素，容量 %d）：\n", stack->top + 1, stack->capacity);
    printf("   栈顶 -> ");

    // 从栈顶到栈底打印
    for (int i = stack->top; i >= 0; i--) {
        printf("%d", stack->data[i]);
        if (i > 0) {
            printf(", ");
        }
    }

    printf(" <- 栈底\n");
}

/* ==================== 内部函数实现 ==================== */

/**
 * 栈扩容函数
 * 当栈满时，将容量扩大为原来的 2 倍
 * 使用 realloc 重新分配内存
 * @param stack 目标栈
 * @return 扩容成功返回 true，失败返回 false
 */
static bool stack_resize(Stack *stack) {
    int new_capacity = stack->capacity * 2;

    // 重新分配内存
    int *new_data = (int *)realloc(stack->data, sizeof(int) * new_capacity);
    if (new_data == NULL) {
        printf("[错误] 栈扩容失败，内存不足\n");
        return false;
    }

    // 更新栈的状态
    stack->data = new_data;
    stack->capacity = new_capacity;

    printf("[提示] 栈已扩容，新容量: %d\n", new_capacity);

    return true;
}

/* ==================== 测试主函数 ==================== */

#ifdef STACK_TEST_MAIN

int main(void) {
    printf("========== 栈测试 ==========\n\n");

    // 1. 创建栈
    printf("1. 创建容量为 5 的栈\n");
    Stack *stack = stack_create(5);
    stack_print(stack);

    // 2. 入栈操作
    printf("\n2. 依次入栈：10, 20, 30, 40, 50\n");
    stack_push(stack, 10);
    stack_push(stack, 20);
    stack_push(stack, 30);
    stack_push(stack, 40);
    stack_push(stack, 50);
    stack_print(stack);

    // 3. 测试自动扩容
    printf("\n3. 继续入栈 60（测试自动扩容）\n");
    stack_push(stack, 60);
    stack_print(stack);

    // 4. 查看栈顶元素
    int top_value;
    stack_peek(stack, &top_value);
    printf("\n4. 栈顶元素: %d\n", top_value);
    printf("   栈大小: %d\n", stack_size(stack));

    // 5. 出栈操作
    printf("\n5. 执行三次出栈操作:\n");
    int popped;
    for (int i = 0; i < 3; i++) {
        stack_pop(stack, &popped);
        printf("   第 %d 次出栈: %d\n", i + 1, popped);
    }
    stack_print(stack);

    // 6. 清空栈
    printf("\n6. 清空栈\n");
    stack_clear(stack);
    stack_print(stack);
    printf("   栈是否为空: %s\n", stack_is_empty(stack) ? "是" : "否");

    // 7. 测试空栈出栈
    printf("\n7. 尝试从空栈出栈:\n");
    if (!stack_pop(stack, &popped)) {
        printf("   （预期失败）\n");
    }

    // 8. 销毁栈
    printf("\n8. 销毁栈\n");
    stack_destroy(&stack);
    printf("   栈已销毁，指针为: %p\n", (void *)stack);

    printf("\n========== 测试完成 ==========\n");

    return 0;
}

#endif /* STACK_TEST_MAIN */
