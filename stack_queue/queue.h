/**
 * 队列头文件
 * 描述：定义基于循环数组实现的队列的数据结构和操作接口
 * 作者：巫伟鑫
 * 日期：2024-03-20
 */

#ifndef QUEUE_H
#define QUEUE_H

#include <stdbool.h>

/* ==================== 数据结构定义 ==================== */

/**
 * 队列结构体
 * 使用循环数组实现，支持自动扩容
 * front 指向队头元素的位置
 * rear 指向队尾元素的下一个位置
 * 牺牲一个存储单元来区分队空和队满
 */
typedef struct Queue {
    int *data;      // 数据存储数组
    int front;      // 队头索引
    int rear;       // 队尾索引（下一个可插入的位置）
    int capacity;   // 队列容量（实际存储 capacity-1 个元素）
} Queue;

/* ==================== 函数接口声明 ==================== */

/**
 * 创建一个新的队列
 * @param initial_capacity 初始容量（实际存储数量为 capacity-1）
 * @return 返回指向新队列的指针，创建失败返回 NULL
 */
Queue *queue_create(int initial_capacity);

/**
 * 入队操作
 * 将元素添加到队尾
 * @param queue 目标队列
 * @param value 要入队的元素
 * @return 入队成功返回 true，失败返回 false
 */
bool queue_enqueue(Queue *queue, int value);

/**
 * 出队操作
 * 移除并返回队头元素
 * @param queue 目标队列
 * @param value 输出参数，存储出队的元素
 * @return 出队成功返回 true，失败返回 false
 */
bool queue_dequeue(Queue *queue, int *value);

/**
 * 查看队头元素
 * 不删除，仅获取队头元素的值
 * @param queue 目标队列
 * @param value 输出参数，存储队头元素
 * @return 成功返回 true，失败返回 false
 */
bool queue_front(Queue *queue, int *value);

/**
 * 查看队尾元素
 * 不删除，仅获取队尾元素的值
 * @param queue 目标队列
 * @param value 输出参数，存储队尾元素
 * @return 成功返回 true，失败返回 false
 */
bool queue_rear(Queue *queue, int *value);

/**
 * 判断队列是否为空
 * @param queue 目标队列
 * @return 空返回 true，非空返回 false
 */
bool queue_is_empty(Queue *queue);

/**
 * 判断队列是否已满
 * @param queue 目标队列
 * @return 满返回 true，未满返回 false
 */
bool queue_is_full(Queue *queue);

/**
 * 获取队列大小（元素数量）
 * @param queue 目标队列
 * @return 队列的元素数量
 */
int queue_size(Queue *queue);

/**
 * 获取队列容量
 * @param queue 目标队列
 * @return 队列容量（实际可存储数量为 capacity-1）
 */
int queue_capacity(Queue *queue);

/**
 * 清空队列
 * 不释放内存，仅重置索引
 * @param queue 目标队列
 */
void queue_clear(Queue *queue);

/**
 * 销毁队列
 * 释放所有内存
 * @param queue 队列指针的地址
 */
void queue_destroy(Queue **queue);

/**
 * 打印队列中所有元素
 * @param queue 目标队列
 */
void queue_print(Queue *queue);

#endif /* QUEUE_H */
