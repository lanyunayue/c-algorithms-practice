/**
 * 冒泡排序
 * 描述：冒泡排序算法的 C 语言实现，包含优化版本和完整测试
 * 作者：巫伟鑫
 * 日期：2024-03-20
 */

#include <stdio.h>
#include <stdbool.h>

/* ==================== 函数声明 ==================== */

/**
 * 基础冒泡排序
 * 重复遍历数组，比较相邻元素并交换顺序错误的元素
 * 时间复杂度：O(n²)
 * 空间复杂度：O(1)
 * 稳定性：稳定排序
 * @param arr 待排序数组
 * @param len 数组长度
 */
void bubble_sort(int arr[], int len);

/**
 * 优化版冒泡排序
 * 增加标志位，如果某一轮没有发生交换，说明已经有序，提前结束
 * @param arr 待排序数组
 * @param len 数组长度
 */
void bubble_sort_optimized(int arr[], int len);

/**
 * 双向冒泡排序（鸡尾酒排序）
 * 从左到右、从右到左交替进行冒泡
 * 对于两端接近有序的数组效率更高
 * @param arr 待排序数组
 * @param len 数组长度
 */
void cocktail_sort(int arr[], int len);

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
 * 使用临时变量交换，避免宏定义带来的副作用
 * @param a 第一个整数的指针
 * @param b 第二个整数的指针
 */
void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

/**
 * 基础冒泡排序
 * 
 * 算法思想：
 * 1. 重复遍历数组，每次比较相邻的两个元素
 * 2. 如果它们的顺序错误（前者大于后者），就交换它们
 * 3. 每一轮遍历后，最大的元素会"冒泡"到数组末尾
 * 4. 重复执行直到没有需要交换的元素
 *
 * 时间复杂度分析：
 * - 最好情况：O(n)，数组已有序时（优化版本）
 * - 最坏情况：O(n²)，数组逆序时
 * - 平均情况：O(n²)
 *
 * 空间复杂度：O(1)，只使用常数级别的额外空间
 *
 * 稳定性：稳定排序，相等元素的相对顺序不变
 *
 * @param arr 待排序数组
 * @param len 数组长度
 */
void bubble_sort(int arr[], int len) {
    // 参数校验
    if (arr == NULL || len <= 1) {
        return;
    }

    // 外层循环：控制排序轮数，共需 len-1 轮
    for (int i = 0; i < len - 1; i++) {
        // 内层循环：每轮比较相邻元素
        // 每轮结束后，末尾的 i+1 个元素已经有序
        for (int j = 0; j < len - 1 - i; j++) {
            // 如果前一个元素大于后一个元素，交换它们
            if (arr[j] > arr[j + 1]) {
                swap(&arr[j], &arr[j + 1]);
            }
        }
    }
}

/**
 * 优化版冒泡排序
 * 
 * 优化点：
 * 1. 增加 swapped 标志位，如果某一轮没有发生交换，说明数组已经有序
 * 2. 提前终止排序，减少不必要的比较
 *
 * 对于接近有序的数组，优化效果明显
 * 最好情况下时间复杂度降为 O(n)
 *
 * @param arr 待排序数组
 * @param len 数组长度
 */
void bubble_sort_optimized(int arr[], int len) {
    // 参数校验
    if (arr == NULL || len <= 1) {
        return;
    }

    bool swapped;  // 标记本轮是否发生了交换

    // 外层循环：控制排序轮数
    for (int i = 0; i < len - 1; i++) {
        swapped = false;  // 每轮开始前重置标志

        // 内层循环：每轮比较相邻元素
        for (int j = 0; j < len - 1 - i; j++) {
            if (arr[j] > arr[j + 1]) {
                swap(&arr[j], &arr[j + 1]);
                swapped = true;  // 标记发生了交换
            }
        }

        // 如果本轮没有发生交换，说明数组已经有序，提前退出
        if (!swapped) {
            break;
        }
    }
}

/**
 * 双向冒泡排序（鸡尾酒排序）
 * 
 * 算法思想：
 * 1. 先从左到右进行一轮冒泡，将最大值移到右端
 * 2. 再从右到左进行一轮冒泡，将最小值移到左端
 * 3. 重复上述过程，直到没有交换发生
 *
 * 适用场景：
 * 对于数组两端都比较接近有序的情况，比普通冒泡排序效率高
 * 例如：[2, 3, 4, 5, 1]，普通冒泡需要 4 轮，鸡尾酒排序只需 2 轮
 *
 * @param arr 待排序数组
 * @param len 数组长度
 */
void cocktail_sort(int arr[], int len) {
    // 参数校验
    if (arr == NULL || len <= 1) {
        return;
    }

    bool swapped = true;
    int start = 0;       // 未排序部分的起始索引
    int end = len - 1;   // 未排序部分的结束索引

    while (swapped) {
        swapped = false;

        // 第一轮：从左到右冒泡，将最大值移到右端
        for (int i = start; i < end; i++) {
            if (arr[i] > arr[i + 1]) {
                swap(&arr[i], &arr[i + 1]);
                swapped = true;
            }
        }

        // 如果没有交换，说明已经有序
        if (!swapped) {
            break;
        }

        // 右端已经有序，缩小范围
        end--;
        swapped = false;

        // 第二轮：从右到左冒泡，将最小值移到左端
        for (int i = end; i > start; i--) {
            if (arr[i] < arr[i - 1]) {
                swap(&arr[i], &arr[i - 1]);
                swapped = true;
            }
        }

        // 左端已经有序，缩小范围
        start++;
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
    printf("========== 冒泡排序测试 ==========\n\n");

    // 测试数据
    int arr1[] = {64, 34, 25, 12, 22, 11, 90};
    int arr2[] = {64, 34, 25, 12, 22, 11, 90};
    int arr3[] = {2, 3, 4, 5, 1, 6, 7, 8};
    int len1 = sizeof(arr1) / sizeof(arr1[0]);
    int len2 = sizeof(arr2) / sizeof(arr2[0]);
    int len3 = sizeof(arr3) / sizeof(arr3[0]);

    // 1. 基础冒泡排序
    printf("1. 基础冒泡排序\n");
    printf("   排序前: ");
    print_array(arr1, len1);
    bubble_sort(arr1, len1);
    printf("   排序后: ");
    print_array(arr1, len1);

    // 2. 优化版冒泡排序
    printf("\n2. 优化版冒泡排序\n");
    printf("   排序前: ");
    print_array(arr2, len2);
    bubble_sort_optimized(arr2, len2);
    printf("   排序后: ");
    print_array(arr2, len2);

    // 3. 鸡尾酒排序
    printf("\n3. 鸡尾酒排序（双向冒泡）\n");
    printf("   排序前: ");
    print_array(arr3, len3);
    cocktail_sort(arr3, len3);
    printf("   排序后: ");
    print_array(arr3, len3);

    // 4. 边界测试
    printf("\n4. 边界测试\n");

    // 空数组
    printf("   空数组: ");
    bubble_sort(NULL, 0);
    printf("通过\n");

    // 单个元素
    int single[] = {1};
    printf("   单元素: ");
    bubble_sort(single, 1);
    print_array(single, 1);

    // 已有序数组
    int sorted[] = {1, 2, 3, 4, 5};
    printf("   已有序: ");
    bubble_sort_optimized(sorted, 5);
    print_array(sorted, 5);

    // 逆序数组
    int reverse[] = {5, 4, 3, 2, 1};
    printf("   逆序数组: ");
    bubble_sort_optimized(reverse, 5);
    print_array(reverse, 5);

    printf("\n========== 测试完成 ==========\n");

    return 0;
}
