/**
 * 单链表实现文件
 * 描述：单链表所有操作的具体实现
 * 作者：巫伟鑫
 * 日期：2024-03-20
 */

#include "singly_linked_list.h"
#include <stdio.h>
#include <stdlib.h>

/* ==================== 函数实现 ==================== */

/**
 * 创建一个新的空链表
 * 分配链表结构体内存并初始化成员
 * @return 返回指向新链表的指针，创建失败返回 NULL
 */
SinglyLinkedList *sll_create(void) {
    // 分配链表结构体内存
    SinglyLinkedList *list = (SinglyLinkedList *)malloc(sizeof(SinglyLinkedList));
    if (list == NULL) {
        printf("[错误] 内存分配失败，无法创建链表\n");
        return NULL;
    }

    // 初始化链表成员
    list->head = NULL;
    list->size = 0;

    return list;
}

/**
 * 创建一个新的节点
 * 分配节点内存并设置数据域和指针域
 * @param data 节点存储的数据
 * @return 返回指向新节点的指针，创建失败返回 NULL
 */
ListNode *sll_create_node(int data) {
    ListNode *new_node = (ListNode *)malloc(sizeof(ListNode));
    if (new_node == NULL) {
        printf("[错误] 内存分配失败，无法创建节点\n");
        return NULL;
    }

    new_node->data = data;
    new_node->next = NULL;

    return new_node;
}

/**
 * 在链表头部插入节点
 * 新节点成为新的头节点，原头节点成为第二个节点
 * @param list 目标链表
 * @param data 要插入的数据
 * @return 插入成功返回 true，失败返回 false
 */
bool sll_insert_at_head(SinglyLinkedList *list, int data) {
    // 参数校验
    if (list == NULL) {
        printf("[错误] 链表指针为空\n");
        return false;
    }

    // 创建新节点
    ListNode *new_node = sll_create_node(data);
    if (new_node == NULL) {
        return false;
    }

    // 将新节点插入头部
    new_node->next = list->head;
    list->head = new_node;
    list->size++;

    return true;
}

/**
 * 在链表尾部插入节点
 * 遍历到链表末尾，将新节点添加到最后
 * @param list 目标链表
 * @param data 要插入的数据
 * @return 插入成功返回 true，失败返回 false
 */
bool sll_insert_at_tail(SinglyLinkedList *list, int data) {
    // 参数校验
    if (list == NULL) {
        printf("[错误] 链表指针为空\n");
        return false;
    }

    // 创建新节点
    ListNode *new_node = sll_create_node(data);
    if (new_node == NULL) {
        return false;
    }

    // 如果链表为空，直接作为头节点
    if (list->head == NULL) {
        list->head = new_node;
        list->size++;
        return true;
    }

    // 遍历到链表末尾
    ListNode *current = list->head;
    while (current->next != NULL) {
        current = current->next;
    }

    // 在尾部插入新节点
    current->next = new_node;
    list->size++;

    return true;
}

/**
 * 在指定位置插入节点
 * 找到插入位置的前一个节点，将新节点插入其后
 * @param list 目标链表
 * @param index 插入位置（从0开始）
 * @param data 要插入的数据
 * @return 插入成功返回 true，失败返回 false
 */
bool sll_insert_at_index(SinglyLinkedList *list, int index, int data) {
    // 参数校验
    if (list == NULL) {
        printf("[错误] 链表指针为空\n");
        return false;
    }

    // 检查索引是否合法（可以插入到 size 位置，即尾部）
    if (index < 0 || index > list->size) {
        printf("[错误] 插入位置 %d 不合法，链表长度为 %d\n", index, list->size);
        return false;
    }

    // 插入到头部
    if (index == 0) {
        return sll_insert_at_head(list, data);
    }

    // 插入到尾部
    if (index == list->size) {
        return sll_insert_at_tail(list, data);
    }

    // 创建新节点
    ListNode *new_node = sll_create_node(data);
    if (new_node == NULL) {
        return false;
    }

    // 找到插入位置的前一个节点
    ListNode *prev = list->head;
    for (int i = 0; i < index - 1; i++) {
        prev = prev->next;
    }

    // 插入新节点
    new_node->next = prev->next;
    prev->next = new_node;
    list->size++;

    return true;
}

/**
 * 删除链表中第一个值为 data 的节点
 * 遍历链表找到目标节点，修改指针完成删除
 * @param list 目标链表
 * @param data 要删除的数据值
 * @return 删除成功返回 true，未找到返回 false
 */
bool sll_delete_by_value(SinglyLinkedList *list, int data) {
    // 参数校验
    if (list == NULL || list->head == NULL) {
        return false;
    }

    ListNode *current = list->head;
    ListNode *prev = NULL;

    // 遍历查找目标节点
    while (current != NULL) {
        if (current->data == data) {
            // 找到目标节点
            if (prev == NULL) {
                // 删除的是头节点
                list->head = current->next;
            } else {
                // 删除的是非头节点
                prev->next = current->next;
            }

            // 释放节点内存
            free(current);
            list->size--;
            return true;
        }

        prev = current;
        current = current->next;
    }

    // 未找到目标值
    return false;
}

/**
 * 删除指定位置的节点
 * @param list 目标链表
 * @param index 要删除的节点位置（从0开始）
 * @param deleted_data 输出参数，存储被删除的数据
 * @return 删除成功返回 true，失败返回 false
 */
bool sll_delete_at_index(SinglyLinkedList *list, int index, int *deleted_data) {
    // 参数校验
    if (list == NULL || list->head == NULL) {
        printf("[错误] 链表为空\n");
        return false;
    }

    // 检查索引是否合法
    if (index < 0 || index >= list->size) {
        printf("[错误] 删除位置 %d 不合法，链表长度为 %d\n", index, list->size);
        return false;
    }

    ListNode *to_delete = NULL;

    if (index == 0) {
        // 删除头节点
        to_delete = list->head;
        list->head = to_delete->next;
    } else {
        // 找到要删除节点的前一个节点
        ListNode *prev = list->head;
        for (int i = 0; i < index - 1; i++) {
            prev = prev->next;
        }

        to_delete = prev->next;
        prev->next = to_delete->next;
    }

    // 保存被删除的数据
    if (deleted_data != NULL) {
        *deleted_data = to_delete->data;
    }

    // 释放节点内存
    free(to_delete);
    list->size--;

    return true;
}

/**
 * 查找链表中是否包含指定值的节点
 * @param list 目标链表
 * @param data 要查找的数据值
 * @return 找到返回节点的索引，未找到返回 -1
 */
int sll_search(SinglyLinkedList *list, int data) {
    // 参数校验
    if (list == NULL || list->head == NULL) {
        return -1;
    }

    ListNode *current = list->head;
    int index = 0;

    // 遍历查找
    while (current != NULL) {
        if (current->data == data) {
            return index;
        }
        current = current->next;
        index++;
    }

    return -1;
}

/**
 * 获取指定位置的节点数据
 * @param list 目标链表
 * @param index 节点位置（从0开始）
 * @param data 输出参数，存储获取到的数据
 * @return 获取成功返回 true，失败返回 false
 */
bool sll_get_at(SinglyLinkedList *list, int index, int *data) {
    // 参数校验
    if (list == NULL || list->head == NULL) {
        printf("[错误] 链表为空\n");
        return false;
    }

    // 检查索引是否合法
    if (index < 0 || index >= list->size) {
        printf("[错误] 索引 %d 不合法，链表长度为 %d\n", index, list->size);
        return false;
    }

    // 遍历到目标位置
    ListNode *current = list->head;
    for (int i = 0; i < index; i++) {
        current = current->next;
    }

    // 获取数据
    if (data != NULL) {
        *data = current->data;
    }

    return true;
}

/**
 * 获取链表长度
 * @param list 目标链表
 * @return 链表的节点数量
 */
int sll_get_size(SinglyLinkedList *list) {
    if (list == NULL) {
        return 0;
    }
    return list->size;
}

/**
 * 判断链表是否为空
 * @param list 目标链表
 * @return 空返回 true，非空返回 false
 */
bool sll_is_empty(SinglyLinkedList *list) {
    if (list == NULL) {
        return true;
    }
    return list->size == 0;
}

/**
 * 反转链表
 * 使用三个指针逐个反转节点的指向
 * @param list 目标链表
 * @return 反转成功返回 true，失败返回 false
 */
bool sll_reverse(SinglyLinkedList *list) {
    // 参数校验
    if (list == NULL || list->head == NULL) {
        return false;
    }

    ListNode *prev = NULL;       // 前一个节点
    ListNode *current = list->head;  // 当前节点
    ListNode *next = NULL;       // 下一个节点

    // 遍历反转每个节点的指针
    while (current != NULL) {
        next = current->next;  // 保存下一个节点
        current->next = prev;  // 反转当前节点的指针
        prev = current;        // prev 前移
        current = next;        // current 前移
    }

    // 更新头指针
    list->head = prev;

    return true;
}

/**
 * 打印链表所有元素
 * 从头节点开始遍历并打印每个节点的数据
 * @param list 目标链表
 */
void sll_print(SinglyLinkedList *list) {
    if (list == NULL) {
        printf("[链表不存在]\n");
        return;
    }

    if (list->head == NULL) {
        printf("[空链表]\n");
        return;
    }

    printf("链表内容（共 %d 个节点）：", list->size);
    ListNode *current = list->head;

    while (current != NULL) {
        printf("%d", current->data);
        if (current->next != NULL) {
            printf(" -> ");
        }
        current = current->next;
    }

    printf("\n");
}

/**
 * 清空链表（保留链表结构，删除所有节点）
 * 逐个释放节点内存，最后将头指针置空
 * @param list 目标链表
 */
void sll_clear(SinglyLinkedList *list) {
    if (list == NULL) {
        return;
    }

    ListNode *current = list->head;
    ListNode *next = NULL;

    // 遍历释放所有节点
    while (current != NULL) {
        next = current->next;
        free(current);
        current = next;
    }

    // 重置链表状态
    list->head = NULL;
    list->size = 0;
}

/**
 * 销毁链表（释放所有内存）
 * 先清空所有节点，再释放链表结构体本身
 * @param list 目标链表的指针地址
 */
void sll_destroy(SinglyLinkedList **list) {
    if (list == NULL || *list == NULL) {
        return;
    }

    // 清空所有节点
    sll_clear(*list);

    // 释放链表结构体
    free(*list);
    *list = NULL;
}

/* ==================== 测试主函数 ==================== */

#ifdef SLL_TEST_MAIN

int main(void) {
    printf("========== 单链表测试 ==========\n\n");

    // 1. 创建链表
    printf("1. 创建空链表\n");
    SinglyLinkedList *list = sll_create();
    sll_print(list);

    // 2. 头部插入
    printf("\n2. 头部插入 10, 20, 30\n");
    sll_insert_at_head(list, 10);
    sll_insert_at_head(list, 20);
    sll_insert_at_head(list, 30);
    sll_print(list);

    // 3. 尾部插入
    printf("\n3. 尾部插入 40, 50\n");
    sll_insert_at_tail(list, 40);
    sll_insert_at_tail(list, 50);
    sll_print(list);

    // 4. 指定位置插入
    printf("\n4. 在位置 2 插入 25\n");
    sll_insert_at_index(list, 2, 25);
    sll_print(list);

    // 5. 查找元素
    printf("\n5. 查找元素 25 的位置: %d\n", sll_search(list, 25));
    printf("   查找元素 100 的位置: %d\n", sll_search(list, 100));

    // 6. 获取指定位置元素
    int data;
    sll_get_at(list, 3, &data);
    printf("\n6. 获取位置 3 的元素: %d\n", data);

    // 7. 反转链表
    printf("\n7. 反转链表\n");
    sll_reverse(list);
    sll_print(list);

    // 8. 按值删除
    printf("\n8. 删除值为 25 的节点\n");
    sll_delete_by_value(list, 25);
    sll_print(list);

    // 9. 按位置删除
    int deleted;
    printf("\n9. 删除位置 1 的节点\n");
    sll_delete_at_index(list, 1, &deleted);
    printf("   被删除的元素: %d\n", deleted);
    sll_print(list);

    // 10. 清空链表
    printf("\n10. 清空链表\n");
    sll_clear(list);
    sll_print(list);

    // 11. 销毁链表
    printf("\n11. 销毁链表\n");
    sll_destroy(&list);
    printf("    链表已销毁，指针为: %p\n", (void *)list);

    printf("\n========== 测试完成 ==========\n");

    return 0;
}

#endif /* SLL_TEST_MAIN */
