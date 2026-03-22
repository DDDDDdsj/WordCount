/**
 * WordCount - 统计纯英文文本文件的字符数或单词数
 * 
 * 功能：
 *   -c: 统计字符数（包括空格、制表符、换行符）
 *   -w: 统计单词数（由空格或逗号分隔）
 * 
 * 编译：gcc wordcount.c -o wordcount.exe
 * 使用：wordcount.exe -c input.txt
 *      wordcount.exe -w input.txt
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

/* 函数声明 */
void printUsage(void);
int countChars(const char *filename);
int countWords(const char *filename);
int isWordSeparator(char c);

/**
 * 主函数：解析命令行参数并调用相应的统计函数
 */
int main(int argc, char *argv[]) {
    /* 检查参数个数是否正确 */
    if (argc != 3) {
        printUsage();
        return 1;
    }
    
    /* 根据参数执行相应操作 */
    if (strcmp(argv[1], "-c") == 0) {
        return countChars(argv[2]);
    } else if (strcmp(argv[1], "-w") == 0) {
        return countWords(argv[2]);
    } else {
        printf("错误：无效的参数 '%s'\n", argv[1]);
        printUsage();
        return 1;
    }
}

/**
 * 打印程序使用说明
 */
void printUsage(void) {
    printf("WordCount - 统计文本文件的字符数或单词数\n");
    printf("使用方法：\n");
    printf("  wordcount.exe -c <文件名>   统计字符数\n");
    printf("  wordcount.exe -w <文件名>   统计单词数\n");
    printf("说明：\n");
    printf("  - 空格、水平制表符、换行符均算作字符\n");
    printf("  - 由空格或逗号分隔的都视为单词\n");
}

/**
 * 统计文件的字符数
 */
int countChars(const char *filename) {
    FILE *file;
    char ch;
    int charCount = 0;
    
    /* 尝试打开文件 */
    file = fopen(filename, "r");
    if (file == NULL) {
        printf("错误：无法打开文件 '%s'\n", filename);
        printf("请确保文件存在于当前目录下\n");
        return 1;
    }
    
    /* 逐个读取字符并计数 */
    while ((ch = fgetc(file)) != EOF) {
        charCount++;
    }
    
    /* 关闭文件 */
    fclose(file);
    
    /* 输出结果 */
    printf("字符数：%d\n", charCount);
    
    return 0;
}

/**
 * 判断字符是否为单词分隔符
 * 根据作业要求：由空格或逗号分割的都视为单词
 */
int isWordSeparator(char c) {
    return (c == ' ' || c == ',' || c == '\n' || c == '\t');
}

/**
 * 统计文件的单词数
 * 规则：由空格或逗号分隔的都视为单词
 */
int countWords(const char *filename) {
    FILE *file;
    char ch;
    int wordCount = 0;
    int inWord = 0;  /* 标记是否正在读一个单词 */
    
    /* 尝试打开文件 */
    file = fopen(filename, "r");
    if (file == NULL) {
        printf("错误：无法打开文件 '%s'\n", filename);
        printf("请确保文件存在于当前目录下\n");
        return 1;
    }
    
    /* 逐个读取字符并统计单词数 */
    while ((ch = fgetc(file)) != EOF) {
        if (isWordSeparator(ch)) {
            /* 遇到分隔符，单词结束 */
            inWord = 0;
        } else {
            /* 非分隔符，如果是单词的开始，则计数加1 */
            if (inWord == 0) {
                wordCount++;
                inWord = 1;
            }
        }
    }
    
    /* 关闭文件 */
    fclose(file);
    
    /* 输出结果 */
    printf("单词数：%d\n", wordCount);
    
    return 0;
}
