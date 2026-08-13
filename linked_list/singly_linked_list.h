/**
 * 单链表头文件
 * 描述：定义单链表的数据结构和操作接口
 * 作者：巫伟鑫
 * 日期：2024-03-20
 */

#ifndef SINGLY_LINKED_LIST_H
#define SINGLY_LINKED_LIST_H

#include <stdbool.h>

/* ==================== 数据结构定义 ==================== */

/**
 * 链表节点结构体
 * 包含数据域和指向下一个节点的指针
 */
typedef struct ListNode {
    int data;               // 数据域，存储节点数据
    struct ListNode *next;  // 指针域，指向下一个节点
} ListNode;

/**
 * 单链表结构体
 * 包含头指针和链表长度信息
 */
typedef struct SinglyLinkedList {
    ListNode *head;  // 头指针，指向链表第一个节点
    int size;        // 链表长度（节点数量）
} SinglyLinkedList;

/* ==================== 函数接口声明 ==================== */

/**
 * 创建一个新的空链表
 * @return 返回指向新链表的指针，创建失败返回 NULL
 */
SinglyLinkedList *sll_create(void);

/**
 * 创建一个新的节点
 * @param data 节点存储的数据
 * @return 返回指向新节点的指针，创建失败返回 NULL
 */
ListNode *sll_create_node(int data);

/**
 * 在链表头部插入节点
 * @param list 目标链表
 * @param data 要插入的数据
 * @return 插入成功返回 true，失败返回 false
 */
bool sll_insert_at_head(SinglyLinkedList *list, int data);

/**
 * 在链表尾部插入节点
 * @param list 目标链表
 * @param data 要插入的数据
 * @return 插入成功返回 true，失败返回 false
 */
bool sll_insert_at_tail(SinglyLinkedList *list, int data);

/**
 * 在指定位置插入节点
 * @param list 目标链表
 * @param index 插入位置（从0开始）
 * @param data 要插入的数据
 * @return 插入成功返回 true，失败返回 false
 */
bool sll_insert_at_index(SinglyLinkedList *list, int index, int data);

/**
 * 删除链表中第一个值为 data 的节点
 * @param list 目标链表
 * @param data 要删除的数据值
 * @return 删除成功返回 true，未找到返回 false
 */
bool sll_delete_by_value(SinglyLinkedList *list, int data);

/**
 * 删除指定位置的节点
 * @param list 目标链表
 * @param index 要删除的节点位置（从0开始）
 * @param deleted_data 输出参数，存储被删除的数据
 * @return 删除成功返回 true，失败返回 false
 */
bool sll_delete_at_index(SinglyLinkedList *list, int index, int *deleted_data);

/**
 * 查找链表中是否包含指定值的节点
 * @param list 目标链表
 * @param data 要查找的数据值
 * @return 找到返回节点的索引，未找到返回 -1
 */
int sll_search(SinglyLinkedList *list, int data);

/**
 * 获取指定位置的节点数据
 * @param list 目标链表
 * @param index 节点位置（从0开始）
 * @param data 输出参数，存储获取到的数据
 * @return 获取成功返回 true，失败返回 false
 */
bool sll_get_at(SinglyLinkedList *list, int index, int *data);

/**
 * 获取链表长度
 * @param list 目标链表
 * @return 链表的节点数量
 */
int sll_get_size(SinglyLinkedList *list);

/**
 * 判断链表是否为空
 * @param list 目标链表
 * @return 空返回 true，非空返回 false
 */
bool sll_is_empty(SinglyLinkedList *list);

/**
 * 反转链表
 * @param list 目标链表
 * @return 反转成功返回 true，失败返回 false
 */
bool sll_reverse(SinglyLinkedList *list);

/**
 * 打印链表所有元素
 * @param list 目标链表
 */
void sll_print(SinglyLinkedList *list);

/**
 * 清空链表（保留链表结构，删除所有节点）
 * @param list 目标链表
 */
void sll_clear(SinglyLinkedList *list);

/**
 * 销毁链表（释放所有内存）
 * @param list 目标链表的指针地址
 */
void sll_destroy(SinglyLinkedList **list);

#endif /* SINGLY_LINKED_LIST_H */
