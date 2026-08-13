/**
 * 队列实现文件
 * 描述：基于循环数组的队列的具体实现，支持自动扩容
 * 作者：巫伟鑫
 * 日期：2024-03-20
 */

#include "queue.h"
#include <stdio.h>
#include <stdlib.h>

/* ==================== 内部函数声明 ==================== */

/**
 * 队列扩容函数
 * 当队列满时，将容量扩大为原来的 2 倍
 * @param queue 目标队列
 * @return 扩容成功返回 true，失败返回 false
 */
static bool queue_resize(Queue *queue);

/* ==================== 函数实现 ==================== */

/**
 * 创建一个新的队列
 * 使用循环数组实现，牺牲一个存储单元区分队空和队满
 * @param initial_capacity 初始容量（实际存储数量为 capacity-1）
 * @return 返回指向新队列的指针，创建失败返回 NULL
 */
Queue *queue_create(int initial_capacity) {
    // 校验初始容量，最小为 2（实际存储 1 个元素）
    if (initial_capacity < 2) {
        initial_capacity = 11;  // 默认容量为 11，实际存储 10 个元素
    }

    // 分配队列结构体内存
    Queue *queue = (Queue *)malloc(sizeof(Queue));
    if (queue == NULL) {
        printf("[错误] 内存分配失败，无法创建队列\n");
        return NULL;
    }

    // 分配数据数组内存
    queue->data = (int *)malloc(sizeof(int) * initial_capacity);
    if (queue->data == NULL) {
        printf("[错误] 内存分配失败，无法创建数据数组\n");
        free(queue);
        return NULL;
    }

    // 初始化队列状态
    queue->front = 0;     // 队头从索引 0 开始
    queue->rear = 0;      // 队尾从索引 0 开始（空队列）
    queue->capacity = initial_capacity;

    return queue;
}

/**
 * 入队操作
 * 将元素添加到队尾，队满时自动扩容
 * @param queue 目标队列
 * @param value 要入队的元素
 * @return 入队成功返回 true，失败返回 false
 */
bool queue_enqueue(Queue *queue, int value) {
    // 参数校验
    if (queue == NULL) {
        printf("[错误] 队列指针为空\n");
        return false;
    }

    // 检查是否已满，满则扩容
    if (queue_is_full(queue)) {
        if (!queue_resize(queue)) {
            return false;
        }
    }

    // 元素入队
    queue->data[queue->rear] = value;
    // rear 指针循环后移
    queue->rear = (queue->rear + 1) % queue->capacity;

    return true;
}

/**
 * 出队操作
 * 移除并返回队头元素
 * @param queue 目标队列
 * @param value 输出参数，存储出队的元素
 * @return 出队成功返回 true，失败返回 false
 */
bool queue_dequeue(Queue *queue, int *value) {
    // 参数校验
    if (queue == NULL) {
        printf("[错误] 队列指针为空\n");
        return false;
    }

    // 检查队列是否为空
    if (queue_is_empty(queue)) {
        printf("[错误] 队列为空，无法出队\n");
        return false;
    }

    // 取出队头元素
    if (value != NULL) {
        *value = queue->data[queue->front];
    }

    // front 指针循环后移
    queue->front = (queue->front + 1) % queue->capacity;

    return true;
}

/**
 * 查看队头元素
 * 不修改队列状态，仅获取队头元素的值
 * @param queue 目标队列
 * @param value 输出参数，存储队头元素
 * @return 成功返回 true，失败返回 false
 */
bool queue_front(Queue *queue, int *value) {
    // 参数校验
    if (queue == NULL) {
        printf("[错误] 队列指针为空\n");
        return false;
    }

    // 检查队列是否为空
    if (queue_is_empty(queue)) {
        printf("[错误] 队列为空，无法查看队头\n");
        return false;
    }

    // 获取队头元素
    if (value != NULL) {
        *value = queue->data[queue->front];
    }

    return true;
}

/**
 * 查看队尾元素
 * 不修改队列状态，仅获取队尾元素的值
 * @param queue 目标队列
 * @param value 输出参数，存储队尾元素
 * @return 成功返回 true，失败返回 false
 */
bool queue_rear(Queue *queue, int *value) {
    // 参数校验
    if (queue == NULL) {
        printf("[错误] 队列指针为空\n");
        return false;
    }

    // 检查队列是否为空
    if (queue_is_empty(queue)) {
        printf("[错误] 队列为空，无法查看队尾\n");
        return false;
    }

    // 计算队尾元素的实际位置（rear 的前一个位置）
    int rear_index = (queue->rear - 1 + queue->capacity) % queue->capacity;

    // 获取队尾元素
    if (value != NULL) {
        *value = queue->data[rear_index];
    }

    return true;
}

/**
 * 判断队列是否为空
 * 当 front == rear 时队列为空
 * @param queue 目标队列
 * @return 空返回 true，非空返回 false
 */
bool queue_is_empty(Queue *queue) {
    if (queue == NULL) {
        return true;
    }
    return queue->front == queue->rear;
}

/**
 * 判断队列是否已满
 * 当 (rear + 1) % capacity == front 时队列已满
 * 牺牲一个存储单元来区分队空和队满
 * @param queue 目标队列
 * @return 满返回 true，未满返回 false
 */
bool queue_is_full(Queue *queue) {
    if (queue == NULL) {
        return true;
    }
    return (queue->rear + 1) % queue->capacity == queue->front;
}

/**
 * 获取队列大小（元素数量）
 * 使用公式：(rear - front + capacity) % capacity
 * @param queue 目标队列
 * @return 队列的元素数量
 */
int queue_size(Queue *queue) {
    if (queue == NULL) {
        return 0;
    }
    return (queue->rear - queue->front + queue->capacity) % queue->capacity;
}

/**
 * 获取队列容量
 * @param queue 目标队列
 * @return 队列容量（实际可存储数量为 capacity-1）
 */
int queue_capacity(Queue *queue) {
    if (queue == NULL) {
        return 0;
    }
    return queue->capacity;
}

/**
 * 清空队列
 * 仅重置 front 和 rear 指针，不释放内存
 * @param queue 目标队列
 */
void queue_clear(Queue *queue) {
    if (queue == NULL) {
        return;
    }
    queue->front = 0;
    queue->rear = 0;
}

/**
 * 销毁队列
 * 释放数据数组和队列结构体的内存
 * @param queue 队列指针的地址
 */
void queue_destroy(Queue **queue) {
    if (queue == NULL || *queue == NULL) {
        return;
    }

    // 释放数据数组
    if ((*queue)->data != NULL) {
        free((*queue)->data);
        (*queue)->data = NULL;
    }

    // 释放队列结构体
    free(*queue);
    *queue = NULL;
}

/**
 * 打印队列中所有元素
 * 从队头到队尾依次打印
 * @param queue 目标队列
 */
void queue_print(Queue *queue) {
    if (queue == NULL) {
        printf("[队列不存在]\n");
        return;
    }

    if (queue_is_empty(queue)) {
        printf("[空队列]\n");
        return;
    }

    printf("队列内容（共 %d 个元素，容量 %d）：\n", queue_size(queue), queue->capacity);
    printf("   队头 -> ");

    // 从队头到队尾遍历
    int i = queue->front;
    while (i != queue->rear) {
        printf("%d", queue->data[i]);
        i = (i + 1) % queue->capacity;
        if (i != queue->rear) {
            printf(", ");
        }
    }

    printf(" <- 队尾\n");
}

/* ==================== 内部函数实现 ==================== */

/**
 * 队列扩容函数
 * 当队列满时，将容量扩大为原来的 2 倍
 * 扩容时需要将原队列的数据按顺序复制到新数组的开头
 * @param queue 目标队列
 * @return 扩容成功返回 true，失败返回 false
 */
static bool queue_resize(Queue *queue) {
    int old_capacity = queue->capacity;
    int new_capacity = old_capacity * 2;

    // 分配新的内存
    int *new_data = (int *)malloc(sizeof(int) * new_capacity);
    if (new_data == NULL) {
        printf("[错误] 队列扩容失败，内存不足\n");
        return false;
    }

    // 将原队列的数据复制到新数组（从索引 0 开始）
    int size = queue_size(queue);
    for (int i = 0; i < size; i++) {
        new_data[i] = queue->data[(queue->front + i) % old_capacity];
    }

    // 释放旧数组
    free(queue->data);

    // 更新队列状态
    queue->data = new_data;
    queue->front = 0;
    queue->rear = size;
    queue->capacity = new_capacity;

    printf("[提示] 队列已扩容，新容量: %d\n", new_capacity);

    return true;
}

/* ==================== 测试主函数 ==================== */

#ifdef QUEUE_TEST_MAIN

int main(void) {
    printf("========== 队列测试 ==========\n\n");

    // 1. 创建队列
    printf("1. 创建容量为 6 的队列（实际存储 5 个元素）\n");
    Queue *queue = queue_create(6);
    queue_print(queue);

    // 2. 入队操作
    printf("\n2. 依次入队：10, 20, 30, 40, 50\n");
    queue_enqueue(queue, 10);
    queue_enqueue(queue, 20);
    queue_enqueue(queue, 30);
    queue_enqueue(queue, 40);
    queue_enqueue(queue, 50);
    queue_print(queue);
    printf("   队列是否已满: %s\n", queue_is_full(queue) ? "是" : "否");

    // 3. 测试自动扩容
    printf("\n3. 继续入队 60（测试自动扩容）\n");
    queue_enqueue(queue, 60);
    queue_print(queue);

    // 4. 查看队头和队尾
    int front_val, rear_val;
    queue_front(queue, &front_val);
    queue_rear(queue, &rear_val);
    printf("\n4. 队头元素: %d\n", front_val);
    printf("   队尾元素: %d\n", rear_val);
    printf("   队列大小: %d\n", queue_size(queue));

    // 5. 出队操作
    printf("\n5. 执行三次出队操作:\n");
    int dequeued;
    for (int i = 0; i < 3; i++) {
        queue_dequeue(queue, &dequeued);
        printf("   第 %d 次出队: %d\n", i + 1, dequeued);
    }
    queue_print(queue);

    // 6. 继续入队（测试循环特性）
    printf("\n6. 继续入队 70, 80（测试循环数组特性）\n");
    queue_enqueue(queue, 70);
    queue_enqueue(queue, 80);
    queue_print(queue);

    // 7. 清空队列
    printf("\n7. 清空队列\n");
    queue_clear(queue);
    queue_print(queue);
    printf("   队列是否为空: %s\n", queue_is_empty(queue) ? "是" : "否");

    // 8. 测试空队列出队
    printf("\n8. 尝试从空队列出队:\n");
    if (!queue_dequeue(queue, &dequeued)) {
        printf("   （预期失败）\n");
    }

    // 9. 销毁队列
    printf("\n9. 销毁队列\n");
    queue_destroy(&queue);
    printf("   队列已销毁，指针为: %p\n", (void *)queue);

    printf("\n========== 测试完成 ==========\n");

    return 0;
}

#endif /* QUEUE_TEST_MAIN */
