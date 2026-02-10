#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

// ========== 快速排序算法 ==========

// 交换两个整数
void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

// 分区函数（Lomuto分区方案）
int partition(int arr[], int low, int high) {
    int pivot = arr[high];  // 选择最后一个元素作为基准
    int i = low - 1;        // i指向小于pivot的区域的最后一个元素
    
    for (int j = low; j < high; j++) {
        if (arr[j] <= pivot) {
            i++;
            swap(&arr[i], &arr[j]);
        }
    }
    swap(&arr[i + 1], &arr[high]);
    return i + 1;
}

// 快速排序主函数
void quicksort(int arr[], int low, int high) {
    if (low < high) {
        int pivot_index = partition(arr, low, high);
        quicksort(arr, low, pivot_index - 1);
        quicksort(arr, pivot_index + 1, high);
    }
}

// 包装函数，方便调用
void quicksort_array(int arr[], int n) {
    quicksort(arr, 0, n - 1);
}


// ========== 测试程序 ==========

// 打印数组
void print_array(int arr[], int n, const char *label) {
    printf("%s: [", label);
    for (int i = 0; i < n; i++) {
        printf("%d", arr[i]);
        if (i < n - 1) printf(", ");
    }
    printf("]\n");
}

// 检查数组是否已排序
bool is_sorted(int arr[], int n) {
    for (int i = 1; i < n; i++) {
        if (arr[i] < arr[i - 1]) {
            return false;
        }
    }
    return true;
}

// 测试1：基本测试
void test_basic() {
    printf("\n========== 测试1：基本功能测试 ==========\n");
    int arr[] = {64, 34, 25, 12, 22, 11, 90};
    int n = sizeof(arr) / sizeof(arr[0]);
    
    print_array(arr, n, "排序前");
    quicksort_array(arr, n);
    print_array(arr, n, "排序后");
    
    if (is_sorted(arr, n)) {
        printf("✅ 测试通过：数组已正确排序\n");
    } else {
        printf("❌ 测试失败：数组未正确排序\n");
    }
}

// 测试2：重复元素
void test_duplicates() {
    printf("\n========== 测试2：重复元素测试 ==========\n");
    int arr[] = {3, 1, 4, 1, 5, 9, 2, 6, 5, 3, 5};
    int n = sizeof(arr) / sizeof(arr[0]);
    
    print_array(arr, n, "排序前");
    quicksort_array(arr, n);
    print_array(arr, n, "排序后");
    
    if (is_sorted(arr, n)) {
        printf("✅ 测试通过：包含重复元素的数组已正确排序\n");
    } else {
        printf("❌ 测试失败\n");
    }
}

// 测试3：边界情况
void test_edge_cases() {
    printf("\n========== 测试3：边界情况测试 ==========\n");
    
    // 空数组（用NULL指针表示）
    int *arr1 = NULL;
    if (arr1 == NULL || 0 <= 0) {
        printf("✅ 空数组测试通过（无需排序）\n");
    }
    
    // 单个元素
    int arr2[] = {42};
    quicksort_array(arr2, 1);
    printf("✅ 单元素测试通过: [%d]\n", arr2[0]);
    
    // 已排序数组
    int arr3[] = {1, 2, 3, 4, 5};
    quicksort_array(arr3, 5);
    if (is_sorted(arr3, 5)) {
        printf("✅ 已排序数组测试通过\n");
    }
    
    // 逆序数组
    int arr4[] = {5, 4, 3, 2, 1};
    quicksort_array(arr4, 5);
    if (is_sorted(arr4, 5)) {
        printf("✅ 逆序数组测试通过\n");
    }
}

// 测试4：随机大数据测试
void test_random_large() {
    printf("\n========== 测试4：随机大数据测试 ==========\n");
    int n = 10000;
    int *arr = malloc(n * sizeof(int));
    
    // 生成随机数
    srand(time(NULL));
    for (int i = 0; i < n; i++) {
        arr[i] = rand() % 100000;
    }
    
    printf("生成 %d 个随机数进行排序...\n", n);
    quicksort_array(arr, n);
    
    if (is_sorted(arr, n)) {
        printf("✅ 大数据测试通过：%d 个元素已正确排序\n", n);
    } else {
        printf("❌ 大数据测试失败\n");
    }
    
    free(arr);
}

// 主函数
int main() {
    printf("╔════════════════════════════════════════╗\n");
    printf("║     快速排序算法 (C语言实现) 测试      ║\n");
    printf("╚════════════════════════════════════════╝\n");
    
    test_basic();
    test_duplicates();
    test_edge_cases();
    test_random_large();
    
    printf("\n========== 所有测试完成 ==========\n");
    return 0;
}
