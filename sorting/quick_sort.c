/**
 * 快速排序
 * 描述：快速排序算法的 C 语言实现，包含多种分区方案和优化
 * 作者：巫伟鑫
 * 日期：2024-03-20
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

/* ==================== 函数声明 ==================== */

/**
 * 快速排序（Lomuto 分区方案）
 * 选择最后一个元素作为基准
 * 时间复杂度：平均 O(n log n)，最坏 O(n²)
 * 空间复杂度：O(log n)
 * 稳定性：不稳定排序
 * @param arr 待排序数组
 * @param low 起始索引
 * @param high 结束索引
 */
void quick_sort(int arr[], int low, int high);

/**
 * 快速排序（Hoare 分区方案）
 * 使用双指针从两端向中间扫描
 * 比 Lomuto 方案更高效，交换次数更少
 * @param arr 待排序数组
 * @param low 起始索引
 * @param high 结束索引
 */
void quick_sort_hoare(int arr[], int low, int high);

/**
 * 随机化快速排序
 * 随机选择基准元素，避免最坏情况
 * @param arr 待排序数组
 * @param low 起始索引
 * @param high 结束索引
 */
void quick_sort_random(int arr[], int low, int high);

/**
 * Lomuto 分区函数
 * 选择最后一个元素作为基准，将数组分为两部分
 * @param arr 待分区数组
 * @param low 起始索引
 * @param high 结束索引
 * @return 基准元素的最终位置
 */
int partition(int arr[], int low, int high);

/**
 * Hoare 分区函数
 * 使用双指针法，从两端向中间扫描
 * @param arr 待分区数组
 * @param low 起始索引
 * @param high 结束索引
 * @return 分区点索引
 */
int hoare_partition(int arr[], int low, int high);

/**
 * 随机化分区函数
 * 随机选择一个元素作为基准，然后交换到末尾
 * @param arr 待分区数组
 * @param low 起始索引
 * @param high 结束索引
 * @return 基准元素的最终位置
 */
int random_partition(int arr[], int low, int high);

/**
 * 交换两个整数的值
 * @param a 第一个整数的指针
 * @param b 第二个整数的指针
 */
void swap(int *a, int *b);

/**
 * 打印数组
 * @param arr 数组
 * @param len 数组长度
 */
void print_array(int arr[], int len);

/* ==================== 函数实现 ==================== */

/**
 * 交换两个整数的值
 * @param a 第一个整数的指针
 * @param b 第二个整数的指针
 */
void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

/**
 * Lomuto 分区函数
 * 
 * 算法思想：
 * 1. 选择最后一个元素作为基准（pivot）
 * 2. 使用指针 i 标记小于基准的区域边界
 * 3. 遍历数组，将小于基准的元素交换到左侧
 * 4. 最后将基准元素放到正确的位置
 *
 * @param arr 待分区数组
 * @param low 起始索引
 * @param high 结束索引
 * @return 基准元素的最终位置
 */
int partition(int arr[], int low, int high) {
    // 选择最后一个元素作为基准
    int pivot = arr[high];

    // i 是小于基准的区域的边界索引
    // 初始时，小于基准的区域为空
    int i = low - 1;

    // 遍历从 low 到 high-1 的元素
    for (int j = low; j < high; j++) {
        // 如果当前元素小于等于基准
        if (arr[j] <= pivot) {
            i++;  // 扩展小于基准的区域
            swap(&arr[i], &arr[j]);  // 将当前元素交换到左侧
        }
    }

    // 将基准元素放到正确的位置（i+1）
    swap(&arr[i + 1], &arr[high]);

    // 返回基准元素的位置
    return i + 1;
}

/**
 * Hoare 分区函数
 * 
 * 算法思想：
 * 1. 选择第一个元素作为基准
 * 2. 使用两个指针 i 和 j 分别从两端向中间扫描
 * 3. i 找到第一个大于等于基准的元素
 * 4. j 找到第一个小于等于基准的元素
 * 5. 交换这两个元素，继续扫描直到 i >= j
 *
 * 相比 Lomuto 方案，Hoare 方案的交换次数更少，效率更高
 *
 * @param arr 待分区数组
 * @param low 起始索引
 * @param high 结束索引
 * @return 分区点索引
 */
int hoare_partition(int arr[], int low, int high) {
    // 选择第一个元素作为基准
    int pivot = arr[low];

    int i = low - 1;   // 左指针，从左端开始
    int j = high + 1;  // 右指针，从右端开始

    while (1) {
        // 从左向右找第一个大于等于基准的元素
        do {
            i++;
        } while (arr[i] < pivot);

        // 从右向左找第一个小于等于基准的元素
        do {
            j--;
        } while (arr[j] > pivot);

        // 如果两个指针相遇，返回 j
        if (i >= j) {
            return j;
        }

        // 交换两个指针指向的元素
        swap(&arr[i], &arr[j]);
    }
}

/**
 * 随机化分区函数
 * 
 * 优化思路：
 * 当数组已经有序或接近有序时，固定选择末尾元素作为基准
 * 会导致快速排序退化为 O(n²) 的时间复杂度。
 * 随机选择基准可以有效避免这种最坏情况。
 *
 * @param arr 待分区数组
 * @param low 起始索引
 * @param high 结束索引
 * @return 基准元素的最终位置
 */
int random_partition(int arr[], int low, int high) {
    // 生成 [low, high] 范围内的随机索引
    int random_index = low + rand() % (high - low + 1);

    // 将随机选中的元素交换到末尾
    swap(&arr[random_index], &arr[high]);

    // 使用 Lomuto 分区方案
    return partition(arr, low, high);
}

/**
 * 快速排序（Lomuto 分区方案）
 * 
 * 算法思想（分治法）：
 * 1. 选择一个基准元素（pivot）
 * 2. 分区：将数组分成两部分，小于基准的放左边，大于基准的放右边
 * 3. 递归：对左右两部分分别进行快速排序
 *
 * 时间复杂度分析：
 * - 最好情况：O(n log n)，每次分区都将数组均匀分成两部分
 * - 最坏情况：O(n²)，数组已经有序或所有元素相等
 * - 平均情况：O(n log n)
 *
 * 空间复杂度：O(log n)，递归调用栈的深度
 *
 * 稳定性：不稳定排序
 *
 * @param arr 待排序数组
 * @param low 起始索引
 * @param high 结束索引
 */
void quick_sort(int arr[], int low, int high) {
    // 递归终止条件：区间长度小于等于 1
    if (low < high) {
        // 分区操作，获取基准元素的位置
        int pi = partition(arr, low, high);

        // 递归排序左半部分（基准左侧）
        quick_sort(arr, low, pi - 1);

        // 递归排序右半部分（基准右侧）
        quick_sort(arr, pi + 1, high);
    }
}

/**
 * 快速排序（Hoare 分区方案）
 * 
 * 使用 Hoare 分区方案的快速排序
 * Hoare 方案比 Lomuto 方案平均效率更高
 *
 * @param arr 待排序数组
 * @param low 起始索引
 * @param high 结束索引
 */
void quick_sort_hoare(int arr[], int low, int high) {
    if (low < high) {
        // 使用 Hoare 分区
        int pi = hoare_partition(arr, low, high);

        // 注意：Hoare 分区返回的 j 不包含基准的确切位置
        // 所以递归区间是 [low, pi] 和 [pi+1, high]
        quick_sort_hoare(arr, low, pi);
        quick_sort_hoare(arr, pi + 1, high);
    }
}

/**
 * 随机化快速排序
 * 
 * 使用随机选择基准的方式，避免最坏情况
 * 对于已经有序的数组也能达到 O(n log n) 的平均时间复杂度
 *
 * @param arr 待排序数组
 * @param low 起始索引
 * @param high 结束索引
 */
void quick_sort_random(int arr[], int low, int high) {
    if (low < high) {
        // 使用随机化分区
        int pi = random_partition(arr, low, high);

        // 递归排序左右两部分
        quick_sort_random(arr, low, pi - 1);
        quick_sort_random(arr, pi + 1, high);
    }
}

/**
 * 打印数组
 * @param arr 数组
 * @param len 数组长度
 */
void print_array(int arr[], int len) {
    if (arr == NULL || len <= 0) {
        printf("[空数组]\n");
        return;
    }

    printf("[");
    for (int i = 0; i < len; i++) {
        printf("%d", arr[i]);
        if (i < len - 1) {
            printf(", ");
        }
    }
    printf("]\n");
}

/* ==================== 测试主函数 ==================== */

int main(void) {
    printf("========== 快速排序测试 ==========\n\n");

    // 初始化随机数种子（用于随机化快速排序）
    srand((unsigned int)time(NULL));

    // 测试数据
    int arr1[] = {64, 34, 25, 12, 22, 11, 90, 45, 78, 33};
    int arr2[] = {64, 34, 25, 12, 22, 11, 90, 45, 78, 33};
    int arr3[] = {64, 34, 25, 12, 22, 11, 90, 45, 78, 33};
    int len = sizeof(arr1) / sizeof(arr1[0]);

    // 1. Lomuto 分区方案
    printf("1. 快速排序（Lomuto 分区）\n");
    printf("   排序前: ");
    print_array(arr1, len);
    quick_sort(arr1, 0, len - 1);
    printf("   排序后: ");
    print_array(arr1, len);

    // 2. Hoare 分区方案
    printf("\n2. 快速排序（Hoare 分区）\n");
    printf("   排序前: ");
    print_array(arr2, len);
    quick_sort_hoare(arr2, 0, len - 1);
    printf("   排序后: ");
    print_array(arr2, len);

    // 3. 随机化快速排序
    printf("\n3. 随机化快速排序\n");
    printf("   排序前: ");
    print_array(arr3, len);
    quick_sort_random(arr3, 0, len - 1);
    printf("   排序后: ");
    print_array(arr3, len);

    // 4. 边界测试
    printf("\n4. 边界测试\n");

    // 单个元素
    int single[] = {1};
    printf("   单元素: ");
    quick_sort(single, 0, 0);
    print_array(single, 1);

    // 已有序数组（测试最坏情况）
    int sorted[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    int sorted_len = sizeof(sorted) / sizeof(sorted[0]);
    printf("   已有序（随机化）: ");
    quick_sort_random(sorted, 0, sorted_len - 1);
    print_array(sorted, sorted_len);

    // 逆序数组
    int reverse[] = {10, 9, 8, 7, 6, 5, 4, 3, 2, 1};
    int reverse_len = sizeof(reverse) / sizeof(reverse[0]);
    printf("   逆序（随机化）: ");
    quick_sort_random(reverse, 0, reverse_len - 1);
    print_array(reverse, reverse_len);

    // 重复元素
    int duplicates[] = {5, 3, 8, 5, 2, 5, 1, 5, 5, 7};
    int dup_len = sizeof(duplicates) / sizeof(duplicates[0]);
    printf("   重复元素: ");
    quick_sort(duplicates, 0, dup_len - 1);
    print_array(duplicates, dup_len);

    printf("\n========== 测试完成 ==========\n");

    return 0;
}
