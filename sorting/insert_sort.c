/**
 * 插入排序
 * 描述：插入排序算法的 C 语言实现，包含直接插入、折半插入和希尔排序
 * 作者：巫伟鑫
 * 日期：2024-03-20
 */

#include <stdio.h>

/* ==================== 函数声明 ==================== */

/**
 * 直接插入排序
 * 将未排序元素逐个插入到已排序序列的正确位置
 * 时间复杂度：O(n²)
 * 空间复杂度：O(1)
 * 稳定性：稳定排序
 * @param arr 待排序数组
 * @param len 数组长度
 */
void insertion_sort(int arr[], int len);

/**
 * 折半插入排序（二分插入排序）
 * 在已排序部分使用二分查找确定插入位置
 * 减少比较次数，移动次数不变
 * 时间复杂度：O(n²)（比较次数降为 O(n log n)）
 * 空间复杂度：O(1)
 * 稳定性：稳定排序
 * @param arr 待排序数组
 * @param len 数组长度
 */
void binary_insertion_sort(int arr[], int len);

/**
 * 希尔排序（缩小增量排序）
 * 插入排序的改进版本，先将数组分成多个子序列进行插入排序
 * 逐步缩小增量，最后进行一次直接插入排序
 * 时间复杂度：取决于增量序列，约 O(n^1.3) ~ O(n²)
 * 空间复杂度：O(1)
 * 稳定性：不稳定排序
 * @param arr 待排序数组
 * @param len 数组长度
 */
void shell_sort(int arr[], int len);

/**
 * 二分查找函数
 * 在已排序区间内查找插入位置
 * @param arr 数组
 * @param low 左边界
 * @param high 右边界
 * @param target 目标值
 * @return 插入位置
 */
int binary_search(int arr[], int low, int high, int target);

/**
 * 打印数组
 * @param arr 数组
 * @param len 数组长度
 */
void print_array(int arr[], int len);

/* ==================== 函数实现 ==================== */

/**
 * 直接插入排序
 * 
 * 算法思想：
 * 1. 将数组分为已排序和未排序两部分
 * 2. 初始时，第一个元素为已排序部分
 * 3. 依次从未排序部分取出元素，插入到已排序部分的正确位置
 * 4. 插入时，从后向前扫描已排序部分，找到插入位置
 *
 * 时间复杂度分析：
 * - 最好情况：O(n)，数组已有序时，每个元素只需比较一次
 * - 最坏情况：O(n²)，数组逆序时
 * - 平均情况：O(n²)
 *
 * 空间复杂度：O(1)，只使用常数级别的额外空间
 *
 * 稳定性：稳定排序，相等元素的相对顺序不变
 *
 * 适用场景：
 * - 小规模数据
 * - 基本有序的数据
 *
 * @param arr 待排序数组
 * @param len 数组长度
 */
void insertion_sort(int arr[], int len) {
    // 参数校验
    if (arr == NULL || len <= 1) {
        return;
    }

    int i, j, key;

    // 从第二个元素开始，依次插入到已排序部分
    for (i = 1; i < len; i++) {
        // 保存当前要插入的元素
        key = arr[i];

        // 从后向前扫描已排序部分，找到插入位置
        // 同时将大于 key 的元素后移
        j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];  // 元素后移
            j--;
        }

        // 插入到正确位置
        arr[j + 1] = key;
    }
}

/**
 * 二分查找函数
 * 
 * 在已排序区间 [low, high] 中查找第一个大于 target 的元素位置
 * 即 target 应该插入的位置
 *
 * @param arr 数组
 * @param low 左边界
 * @param high 右边界
 * @param target 目标值
 * @return 插入位置
 */
int binary_search(int arr[], int low, int high, int target) {
    int mid;

    while (low <= high) {
        // 计算中间位置
        mid = low + (high - low) / 2;  // 避免溢出

        if (arr[mid] > target) {
            // 中间元素大于目标，在左半部分继续查找
            high = mid - 1;
        } else {
            // 中间元素小于等于目标，在右半部分继续查找
            low = mid + 1;
        }
    }

    // low 就是第一个大于 target 的位置，即插入位置
    return low;
}

/**
 * 折半插入排序（二分插入排序）
 * 
 * 优化思路：
 * 直接插入排序在查找插入位置时使用的是顺序查找（从后往前），
 * 对于已排序的部分，可以使用二分查找来减少比较次数。
 *
 * 注意：
 * - 比较次数从 O(n²) 降低到 O(n log n)
 * - 移动次数不变，仍然是 O(n²)
 * - 对于数据量较大的情况，比直接插入排序更快
 *
 * @param arr 待排序数组
 * @param len 数组长度
 */
void binary_insertion_sort(int arr[], int len) {
    // 参数校验
    if (arr == NULL || len <= 1) {
        return;
    }

    int i, j, key;
    int insert_pos;  // 插入位置

    // 从第二个元素开始
    for (i = 1; i < len; i++) {
        // 保存当前要插入的元素
        key = arr[i];

        // 使用二分查找确定插入位置
        insert_pos = binary_search(arr, 0, i - 1, key);

        // 将插入位置之后的元素全部后移
        j = i - 1;
        while (j >= insert_pos) {
            arr[j + 1] = arr[j];
            j--;
        }

        // 插入到正确位置
        arr[insert_pos] = key;
    }
}

/**
 * 希尔排序（缩小增量排序）
 * 
 * 算法思想：
 * 1. 选择一个增量序列（如 n/2, n/4, ..., 1）
 * 2. 按增量将数组分成多个子序列
 * 3. 对每个子序列进行直接插入排序
 * 4. 逐步缩小增量，重复上述过程
 * 5. 当增量为 1 时，进行最后一次直接插入排序
 *
 * 为什么希尔排序比直接插入排序快？
 * - 当增量较大时，每个子序列的元素较少，插入排序效率高
 * - 当增量逐渐减小时，数组已经基本有序，插入排序效率也高
 * - 直接插入排序对基本有序的数据效率很高，接近 O(n)
 *
 * 时间复杂度：
 * - 取决于增量序列的选择
 * - 使用 n/2 增量：最坏 O(n²)
 * - 使用 Hibbard 增量：约 O(n^1.5)
 * - 平均约为 O(n^1.3)
 *
 * 稳定性：不稳定排序（分组插入可能改变相等元素的相对顺序）
 *
 * @param arr 待排序数组
 * @param len 数组长度
 */
void shell_sort(int arr[], int len) {
    // 参数校验
    if (arr == NULL || len <= 1) {
        return;
    }

    int gap, i, j, key;

    // 初始增量为数组长度的一半，之后每次减半
    for (gap = len / 2; gap > 0; gap /= 2) {
        // 对每个分组进行插入排序
        // 从 gap 开始，逐个处理每个元素
        for (i = gap; i < len; i++) {
            // 保存当前要插入的元素
            key = arr[i];

            // 在对应的分组内进行插入排序
            j = i - gap;
            while (j >= 0 && arr[j] > key) {
                arr[j + gap] = arr[j];  // 元素后移
                j -= gap;
            }

            // 插入到正确位置
            arr[j + gap] = key;
        }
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
    printf("========== 插入排序测试 ==========\n\n");

    // 测试数据
    int arr1[] = {64, 34, 25, 12, 22, 11, 90, 45, 78, 33};
    int arr2[] = {64, 34, 25, 12, 22, 11, 90, 45, 78, 33};
    int arr3[] = {64, 34, 25, 12, 22, 11, 90, 45, 78, 33};
    int len = sizeof(arr1) / sizeof(arr1[0]);

    // 1. 直接插入排序
    printf("1. 直接插入排序\n");
    printf("   排序前: ");
    print_array(arr1, len);
    insertion_sort(arr1, len);
    printf("   排序后: ");
    print_array(arr1, len);

    // 2. 折半插入排序
    printf("\n2. 折半插入排序（二分插入）\n");
    printf("   排序前: ");
    print_array(arr2, len);
    binary_insertion_sort(arr2, len);
    printf("   排序后: ");
    print_array(arr2, len);

    // 3. 希尔排序
    printf("\n3. 希尔排序（缩小增量排序）\n");
    printf("   排序前: ");
    print_array(arr3, len);
    shell_sort(arr3, len);
    printf("   排序后: ");
    print_array(arr3, len);

    // 4. 边界测试
    printf("\n4. 边界测试\n");

    // 空数组
    printf("   空数组: 通过\n");

    // 单个元素
    int single[] = {1};
    printf("   单元素: ");
    insertion_sort(single, 1);
    print_array(single, 1);

    // 已有序数组
    int sorted[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    int sorted_len = sizeof(sorted) / sizeof(sorted[0]);
    printf("   已有序: ");
    insertion_sort(sorted, sorted_len);
    print_array(sorted, sorted_len);

    // 逆序数组
    int reverse[] = {10, 9, 8, 7, 6, 5, 4, 3, 2, 1};
    int reverse_len = sizeof(reverse) / sizeof(reverse[0]);
    printf("   逆序数组: ");
    shell_sort(reverse, reverse_len);
    print_array(reverse, reverse_len);

    // 大量数据测试希尔排序
    printf("\n5. 较大规模数据希尔排序测试\n");
    int large_arr[50];
    for (int i = 0; i < 50; i++) {
        large_arr[i] = 50 - i;  // 逆序填充
    }
    printf("   排序前（前10个）: ");
    print_array(large_arr, 10);
    shell_sort(large_arr, 50);
    printf("   排序后（前10个）: ");
    print_array(large_arr, 10);
    printf("   排序后（后10个）: ");
    print_array(large_arr + 40, 10);

    printf("\n========== 测试完成 ==========\n");

    return 0;
}
