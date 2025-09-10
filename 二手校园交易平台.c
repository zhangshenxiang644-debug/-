#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// 用户结构体
typedef struct {
    char username[20]; // 用户名
    char password[20]; // 密码
    char contact[30];  // 联系方式
    int user_id;       // 用户id
    float balance;     // 用户余额
    int points;        // 用户积分
} User;

// 商品结构体
typedef struct {
    int item_id;           // 商品id
    char name[50];         // 商品名
    char description[200]; // 商品描述
    float price;           // 商品价格
    int seller_id;         // 商品卖家id
    int status;            // 商品状态（0-在售，1-已售）
    char category[20];     // 商品分类
    char post_date[20];    // 发布日期
    int view_count;        // 浏览次数
} Item;

// 留言结构体
typedef struct {
    int message_id;      // 留言id
    int item_id;         // 商品id
    int user_id;         // 用户id
    char content[200];   // 留言内容
    char reply[200];     // 回复内容
    char reply_date[20]; // 回复日期
} Message;

// 收藏结构体
typedef struct {
    int favorite_id;     // 收藏id
    int user_id;         // 用户id
    int item_id;         // 商品id
    char date[20];       // 收藏日期
} Favorite;

// 交易记录结构体
typedef struct {
    int transaction_id;  // 交易id
    int item_id;         // 商品id
    int buyer_id;        // 买家id
    int seller_id;       // 卖家id
    float price;         // 交易价格
    char date[20];       // 交易日期
} Transaction;

// 评价结构体
typedef struct {
    int rating_id;       // 评价id
    int transaction_id;   // 交易id
    int user_id;         // 评价用户id
    int score;           // 评分(1-5)
    char comment[200];   // 评价内容
    char date[20];       // 评价日期
} Rating;

// 全局变量
User users[100];           // 用户数组
Item items[500];           // 商品数组
Message messages[1000];    // 留言数组
Favorite favorites[500];   // 收藏数组
Transaction transactions[500]; // 交易记录数组
Rating ratings[500];       // 评价数组

int userCount = 0;         // 用户数量
int itemCount = 0;         // 商品数量
int messageCount = 0;      // 留言数量
int favoriteCount = 0;     // 收藏数量
int transactionCount = 0;  // 交易记录数量
int ratingCount = 0;       // 评价数量
int currentUserId = -1;    // 当前登录用户ID，-1表示未登录

// 函数声明
int register_user(User *user);
int login_user(char *username, char *password);
void save_data();
int load_data();
int post_item(Item *item);
void browse_items();
void browse_by_category(char *category);
void search_items(char *keyword);
void view_my_items(int user_id);
int update_item(int item_id, Item *new_item);
int leave_message(Message *message);
void view_item_messages(int item_id);
int reply_to_message(int message_id, char *reply);
void show_main_menu();
void show_user_menu();
int add_to_favorites(int user_id, int item_id);
void view_favorites(int user_id);
int buy_item(int user_id, int item_id);
void view_transactions(int user_id);
int add_rating(Rating *rating);
void view_ratings(int transaction_id);
void add_balance(int user_id, float amount);
void view_user_info(int user_id);

// 用户注册
int register_user(User *user) {
    // 检查用户名是否已存在
    for (int i = 0; i < userCount; i++) {
        if (strcmp(users[i].username, user->username) == 0) {
            printf("用户名已存在，请选择其他用户名！\n");
            return 0;
        }
    }
    
    // 添加新用户
    user->user_id = userCount + 1;
    user->balance = 0.0;
    user->points = 0;
    users[userCount] = *user;
    userCount++;
    
    // 保存数据
    save_data();
    
    printf("注册成功！您的用户ID是：%d\n", user->user_id);
    return 1;
}

// 用户登录
int login_user(char *username, char *password) {
    for (int i = 0; i < userCount; i++) {
        if (strcmp(users[i].username, username) == 0 && 
            strcmp(users[i].password, password) == 0) {
            currentUserId = users[i].user_id;
            printf("登录成功！欢迎 %s\n", username);
            return 1;
        }
    }
    
    printf("用户名或密码错误！\n");
    return -1;
}

// 保存数据到文件
void save_data() {
    // 保存用户数据
    FILE *userFile = fopen("users.date", "wb");
    if (userFile != NULL) {
        fwrite(&userCount, sizeof(int), 1, userFile);
        //fwrite(存入首地址,数据大小,数据数量,文件指针)
        //将userCount个User结构体数据写入userFile文件中
        fwrite(users, sizeof(User), userCount, userFile);
        fclose(userFile);
    }
    
    // 保存商品数据
    FILE *itemFile = fopen("items.date", "wb");
    if (itemFile != NULL) {
        fwrite(&itemCount, sizeof(int), 1, itemFile);
        fwrite(items, sizeof(Item), itemCount, itemFile);
        fclose(itemFile);
    }
    
    // 保存留言数据
    FILE *messageFile = fopen("messages.date", "wb");
    if (messageFile != NULL) {
        fwrite(&messageCount, sizeof(int), 1, messageFile);
        fwrite(messages, sizeof(Message), messageCount, messageFile);
        fclose(messageFile);
    }
    
    // 保存收藏数据
    FILE *favoriteFile = fopen("favorites.date", "wb");
    if (favoriteFile != NULL) {
        fwrite(&favoriteCount, sizeof(int), 1, favoriteFile);
        fwrite(favorites, sizeof(Favorite), favoriteCount, favoriteFile);
        fclose(favoriteFile);
    }
    
    // 保存交易记录数据
    FILE *transactionFile = fopen("transactions.date", "wb");
    if (transactionFile != NULL) {
        fwrite(&transactionCount, sizeof(int), 1, transactionFile);
        fwrite(transactions, sizeof(Transaction), transactionCount, transactionFile);
        fclose(transactionFile);
    }
    
    // 保存评价数据
    FILE *ratingFile = fopen("ratings.date", "wb");
    if (ratingFile != NULL) {
        fwrite(&ratingCount, sizeof(int), 1, ratingFile);
        fwrite(ratings, sizeof(Rating), ratingCount, ratingFile);
        fclose(ratingFile);
    }
}

// 从文件加载数据
int load_data() {
    // 加载用户数据
    FILE *userFile = fopen("users.date", "rb");
    if (userFile != NULL) {
        fread(&userCount, sizeof(int), 1, userFile);
        fread(users, sizeof(User), userCount, userFile);
        fclose(userFile);
    }
    
    // 加载商品数据
    FILE *itemFile = fopen("items.date", "rb");
    if (itemFile != NULL) {
        fread(&itemCount, sizeof(int), 1, itemFile);
        fread(items, sizeof(Item), itemCount, itemFile);
        fclose(itemFile);
    }
    
    // 加载留言数据
    FILE *messageFile = fopen("messages.date", "rb");
    if (messageFile != NULL) {
        fread(&messageCount, sizeof(int), 1, messageFile);
        fread(messages, sizeof(Message), messageCount, messageFile);
        fclose(messageFile);
    }
    
    // 加载收藏数据
    FILE *favoriteFile = fopen("favorites.date", "rb");
    if (favoriteFile != NULL) {
        fread(&favoriteCount, sizeof(int), 1, favoriteFile);
        fread(favorites, sizeof(Favorite), favoriteCount, favoriteFile);
        fclose(favoriteFile);
    }
    
    // 加载交易记录数据
    FILE *transactionFile = fopen("transactions.date", "rb");
    if (transactionFile != NULL) {
        fread(&transactionCount, sizeof(int), 1, transactionFile);
        fread(transactions, sizeof(Transaction), transactionCount, transactionFile);
        fclose(transactionFile);
    }
    
    // 加载评价数据
    FILE *ratingFile = fopen("ratings.date", "rb");
    if (ratingFile != NULL) {
        fread(&ratingCount, sizeof(int), 1, ratingFile);
        fread(ratings, sizeof(Rating), ratingCount, ratingFile);
        fclose(ratingFile);
    }
    
    return 1;
}

// 发布商品
int post_item(Item *item) {
    if (currentUserId == -1) {
        printf("请先登录！\n");
        return 0;
    }
    
    // 设置商品信息
    item->item_id = itemCount + 1;
    item->seller_id = currentUserId;
    item->status = 0; // 0表示在售
    item->view_count = 0; // 初始浏览次数为0
    
    // 获取当前日期
    //time_t 是一个时间类型，用于表示时间的秒数
    time_t now = time(NULL);
    //localtime()函数将时间秒数转换为本地时间
    struct tm *t = localtime(&now);
    //sprintf()函数将格式化的数据写入字符串中
    //%04d表示4位整数，不足4位用0填充
    //%02d表示2位整数，不足2位用0填充
    sprintf(item->post_date, "%04d-%02d-%02d", 
            t->tm_year + 1900, t->tm_mon + 1, t->tm_mday);
    
    // 添加到商品数组
    items[itemCount] = *item;
    itemCount++;
    
    // 增加用户积分
    for (int i = 0; i < userCount; i++) {
        if (users[i].user_id == currentUserId) {
            users[i].points += 5; // 发布商品奖励5积分
            break;
        }
    }
    
    // 保存数据
    save_data();
    
    printf("商品发布成功!商品ID:%d\n", item->item_id);
    return 1;
}

// 浏览所有商品
void browse_items() {
    if (itemCount == 0) {
        printf("暂无商品信息！\n");
        return;
    }
    
    printf("===== 商品列表 =====\n");
    printf("ID\t名称\t\t价格\t分类\t状态\t发布日期\t浏览次数\n");
    
    for (int i = 0; i < itemCount; i++) {
        printf("%d\t%.20s\t%.2f\t%s\t%s\t%s\t%d\n", 
               items[i].item_id, 
               items[i].name, 
               items[i].price, 
               items[i].category, 
               items[i].status == 0 ? "在售" : "已售", 
               items[i].post_date,
               items[i].view_count);
    }
}

// 按分类浏览商品
void browse_by_category(char *category) {
    if (itemCount == 0) {
        printf("暂无商品信息！\n");
        return;
    }
    
    int found = 0;
    printf("===== %s 分类商品 =====\n", category);
    printf("ID\t名称\t\t价格\t状态\t发布日期\n");
    
    for (int i = 0; i < itemCount; i++) {
        if (strcmp(items[i].category, category) == 0) {
            printf("%d\t%.20s\t%.2f\t%s\t%s\n", 
                   items[i].item_id, 
                   items[i].name, 
                   items[i].price, 
                   items[i].status == 0 ? "在售" : "已售", 
                   items[i].post_date);
            found = 1;
            
            // 增加浏览次数
            items[i].view_count++;
        }
    }
    
    if (!found) {
        printf("该分类下暂无商品！\n");
    }
    
    // 保存数据
    save_data();
}

// 搜索商品
void search_items(char *keyword) {
    if (itemCount == 0) {
        printf("暂无商品信息！\n");
        return;
    }
    
    int found = 0;
    printf("===== 搜索结果：%s =====\n", keyword);
    printf("ID\t名称\t\t价格\t分类\t状态\t发布日期\n");
    
    for (int i = 0; i < itemCount; i++) {
        // 在名称或描述中搜索关键词
        if (strstr(items[i].name, keyword) != NULL || 
            strstr(items[i].description, keyword) != NULL) {
            printf("%d\t%.20s\t%.2f\t%s\t%s\t%s\n", 
                   items[i].item_id, 
                   items[i].name, 
                   items[i].price, 
                   items[i].category, 
                   items[i].status == 0 ? "在售" : "已售", 
                   items[i].post_date);
            found = 1;
            
            // 增加浏览次数
            items[i].view_count++;
        }
    }
    
    if (!found) {
        printf("未找到相关商品！\n");
    }
    
    // 保存数据
    save_data();
}

// 查看我发布的商品
void view_my_items(int user_id) {
    if (currentUserId == -1) {
        printf("请先登录！\n");
        return;
    }
    
    int found = 0;
    printf("===== 我的商品 =====\n");
    printf("ID\t名称\t\t价格\t分类\t状态\t发布日期\t浏览次数\n");
    
    for (int i = 0; i < itemCount; i++) {
        if (items[i].seller_id == user_id) {
            printf("%d\t%.20s\t%.2f\t%s\t%s\t%s\t%d\n", 
                   items[i].item_id, 
                   items[i].name, 
                   items[i].price, 
                   items[i].category, 
                   items[i].status == 0 ? "在售" : "已售", 
                   items[i].post_date,
                   items[i].view_count);
            found = 1;
        }
    }
    
    if (!found) {
        printf("您还没有发布过商品！\n");
    }
}

// 更新商品信息
int update_item(int item_id, Item *new_item) {
    if (currentUserId == -1) {
        printf("请先登录！\n");
        return 0;
    }
    
    for (int i = 0; i < itemCount; i++) {
        if (items[i].item_id == item_id) {
            // 检查是否为该用户的商品
            if (items[i].seller_id != currentUserId) {
                printf("您无权修改此商品信息！\n");
                return 0;
            }
            
            // 保留原有的ID、卖家ID、发布日期和浏览次数
            new_item->item_id = items[i].item_id;
            new_item->seller_id = items[i].seller_id;
            strcpy(new_item->post_date, items[i].post_date);
            new_item->view_count = items[i].view_count;
            
            // 更新商品信息
            items[i] = *new_item;
            
            // 保存数据
            save_data();
            
            printf("商品信息更新成功！\n");
            return 1;
        }
    }
    
    printf("未找到ID为%d的商品!\n", item_id);
    return 0;
}

// 留言询问
int leave_message(Message *message) {
    if (currentUserId == -1) {
        printf("请先登录！\n");
        return 0;
    }
    
    // 检查商品是否存在
    int found = 0;
    for (int i = 0; i < itemCount; i++) {
        if (items[i].item_id == message->item_id) {
            found = 1;
            break;
        }
    }
    
    if (!found) {
        printf("未找到ID为%d的商品!\n", message->item_id);
        return 0;
    }
    
    // 设置留言信息
    message->message_id = messageCount + 1;
    message->user_id = currentUserId;
    message->reply[0] = '\0'; // 初始化为空字符串
    message->reply_date[0] = '\0';
    
    // 添加到留言数组
    messages[messageCount] = *message;
    messageCount++;
    
    // 保存数据
    save_data();
    
    printf("留言成功!留言ID:%d\n", message->message_id);
    return 1;
}

// 查看商品留言
void view_item_messages(int item_id) {
    int found = 0;
    printf("===== 商品ID:%d 的留言 =====\n", item_id);
    
    for (int i = 0; i < messageCount; i++) {
        if (messages[i].item_id == item_id) {
            // 查找留言用户名
            char username[20] = "未知用户";
            for (int j = 0; j < userCount; j++) {
                if (users[j].user_id == messages[i].user_id) {
                    //字符用strcpy复制
                    strcpy(username, users[j].username);
                    break;
                }
            }
            
            printf("留言ID: %d\n", messages[i].message_id);
            printf("用户: %s\n", username);
            printf("内容: %s\n", messages[i].content);
            
            if (strlen(messages[i].reply) > 0) {
                printf("回复: %s\n", messages[i].reply);
                printf("回复日期: %s\n", messages[i].reply_date);
            } else {
                printf("尚未回复\n");
            }
            
            printf("--------------------\n");
            found = 1;
        }
    }
    
    if (!found) {
        printf("该商品暂无留言！\n");
    }
}

// 回复留言
int reply_to_message(int message_id, char *reply) {
    if (currentUserId == -1) {
        printf("请先登录！\n");
        return 0;
    }
    
    for (int i = 0; i < messageCount; i++) {
        if (messages[i].message_id == message_id) {
            // 查找商品
            int found = -1;
            for (int j = 0; j < itemCount; j++) {
                if (items[j].item_id == messages[i].item_id) {
                    found = j;
                    break;
                }
            }
            
            if (found == -1) {
                printf("商品不存在！\n");
                return 0;
            }
            
            // 检查是否为商品卖家
            if (items[found].seller_id != currentUserId) {
                printf("您不是该商品的卖家，无权回复此留言！\n");
                return 0;
            }
            
            // 添加回复
            strcpy(messages[i].reply, reply);
            
            // 获取当前日期
            time_t now = time(NULL);
            struct tm *t = localtime(&now);
            sprintf(messages[i].reply_date, "%04d-%02d-%02d", 
                    t->tm_year + 1900, t->tm_mon + 1, t->tm_mday);
            
            // 保存数据
            save_data();
            
            printf("回复成功！\n");
            return 1;
        }
    }
    
    printf("未找到ID为%d的留言!\n", message_id);
    return 0;
}

// 添加商品到收藏
int add_to_favorites(int user_id, int item_id) {
    if (currentUserId == -1) {
        printf("请先登录！\n");
        return 0;
    }
    
    // 检查商品是否存在
    int found = 0;
    for (int i = 0; i < itemCount; i++) {
        if (items[i].item_id == item_id) {
            found = 1;
            break;
        }
    }
    
    if (!found) {
        printf("未找到ID为%d的商品!\n", item_id);
        return 0;
    }
    
    // 检查是否已经收藏过
    for (int i = 0; i < favoriteCount; i++) {
        if (favorites[i].user_id == user_id && favorites[i].item_id == item_id) {
            printf("您已经收藏过此商品！\n");
            return 0;
        }
    }
    
    // 添加收藏
    if (favoriteCount < 500) {
        favorites[favoriteCount].favorite_id = favoriteCount + 1;
        favorites[favoriteCount].user_id = user_id;
        favorites[favoriteCount].item_id = item_id;
        
        // 获取当前日期
        time_t now = time(NULL);
        struct tm *t = localtime(&now);
        sprintf(favorites[favoriteCount].date, "%04d-%02d-%02d", 
                t->tm_year + 1900, t->tm_mon + 1, t->tm_mday);
        
        favoriteCount++;
        
        // 保存数据
        save_data();
        
        printf("收藏成功！\n");
        return 1;
    } else {
        printf("收藏数量已达上限！\n");
        return 0;
    }
}

// 查看收藏的商品
void view_favorites(int user_id) {
    if (currentUserId == -1) {
        printf("请先登录！\n");
        return;
    }
    
    int found = 0;
    printf("===== 我的收藏 =====\n");
    printf("ID\t商品名称\t\t价格\t分类\t状态\t收藏日期\n");
    
    for (int i = 0; i < favoriteCount; i++) {
        if (favorites[i].user_id == user_id) {
            // 查找商品信息
            for (int j = 0; j < itemCount; j++) {
                if (items[j].item_id == favorites[i].item_id) {
                    printf("%d\t%.20s\t%.2f\t%s\t%s\t%s\n", 
                           items[j].item_id, 
                           items[j].name, 
                           items[j].price, 
                           items[j].category, 
                           items[j].status == 0 ? "在售" : "已售", 
                           favorites[i].date);
                    found = 1;
                    break;
                }
            }
        }
    }
    
    if (!found) {
        printf("您还没有收藏过商品！\n");
    }
}

// 购买商品
int buy_item(int user_id, int item_id) {
    if (currentUserId == -1) {
        printf("请先登录！\n");
        return 0;
    }
    
    // 查找商品
    int item_index = -1;
    for (int i = 0; i < itemCount; i++) {
        if (items[i].item_id == item_id) {
            item_index = i;
            break;
        }
    }
    
    if (item_index == -1) {
        printf("未找到ID为%d的商品！\n", item_id);
        return 0;
    }
    
    // 检查商品是否在售
    if (items[item_index].status != 0) {
        printf("该商品已售出！\n");
        return 0;
    }
    
    // 检查是否为自己的商品
    if (items[item_index].seller_id == user_id) {
        printf("不能购买自己发布的商品！\n");
        return 0;
    }
    
    // 查找用户
    int user_index = -1;
    for (int i = 0; i < userCount; i++) {
        if (users[i].user_id == user_id) {
            user_index = i;
            break;
        }
    }
    
    if (user_index == -1) {
        printf("用户不存在！\n");
        return 0;
    }
    
    // 检查余额是否足够
    if (users[user_index].balance < items[item_index].price) {
        printf("余额不足，请先充值！\n");
        return 0;
    }
    
    // 扣除买家余额
    users[user_index].balance -= items[item_index].price;
    
    // 增加卖家余额
    for (int i = 0; i < userCount; i++) {
        if (users[i].user_id == items[item_index].seller_id) {
            users[i].balance += items[item_index].price;
            break;
        }
    }
    
    // 更新商品状态
    items[item_index].status = 1; // 已售
    
    // 添加交易记录
    if (transactionCount < 500) {
        transactions[transactionCount].transaction_id = transactionCount + 1;
        transactions[transactionCount].item_id = item_id;
        transactions[transactionCount].buyer_id = user_id;
        transactions[transactionCount].seller_id = items[item_index].seller_id;
        transactions[transactionCount].price = items[item_index].price;
        
        // 获取当前日期
        time_t now = time(NULL);
        struct tm *t = localtime(&now);
        sprintf(transactions[transactionCount].date, "%04d-%02d-%02d", 
                t->tm_year + 1900, t->tm_mon + 1, t->tm_mday);
        
        transactionCount++;
    }
    
    // 增加用户积分
    users[user_index].points += 10; // 购买商品奖励10积分
    
    // 保存数据
    save_data();
    
    printf("购买成功！\n");
    return 1;
}

// 查看交易记录
void view_transactions(int user_id) {
    if (currentUserId == -1) {
        printf("请先登录！\n");
        return;
    }
    
    int found = 0;
    printf("===== 我的交易记录 =====\n");
    printf("交易ID\t商品名称\t\t价格\t角色\t交易日期\n");
    
    for (int i = 0; i < transactionCount; i++) {
        if (transactions[i].buyer_id == user_id || transactions[i].seller_id == user_id) {
            // 查找商品信息
            for (int j = 0; j < itemCount; j++) {
                if (items[j].item_id == transactions[i].item_id) {
                    printf("%d\t%.20s\t%.2f\t%s\t%s\n", 
                           transactions[i].transaction_id, 
                           items[j].name, 
                           transactions[i].price, 
                           transactions[i].buyer_id == user_id ? "买家" : "卖家", 
                           transactions[i].date);
                    found = 1;
                    break;
                }
            }
        }
    }
    
    if (!found) {
        printf("您还没有交易记录！\n");
    }
}

// 添加评价
int add_rating(Rating *rating) {
    if (currentUserId == -1) {
        printf("请先登录！\n");
        return 0;
    }
    
    // 检查交易记录是否存在
    int transaction_found = 0;
    for (int i = 0; i < transactionCount; i++) {
        if (transactions[i].transaction_id == rating->transaction_id && 
            transactions[i].buyer_id == currentUserId) {
            transaction_found = 1;
            break;
        }
    }
    
    if (!transaction_found) {
        printf("未找到ID为%d的交易记录或您不是该交易的买家!\n", rating->transaction_id);
        return 0;
    }
    
    // 检查是否已经评价过
    for (int i = 0; i < ratingCount; i++) {
        if (ratings[i].transaction_id == rating->transaction_id && 
            ratings[i].user_id == currentUserId) {
            printf("您已经评价过此交易!\n");
            return 0;
        }
    }
    
    // 添加评价
    if (ratingCount < 500) {
        rating->rating_id = ratingCount + 1;
        rating->user_id = currentUserId;
        
        // 获取当前日期
        time_t now = time(NULL);
        struct tm *t = localtime(&now);
        sprintf(rating->date, "%04d-%02d-%02d", 
                t->tm_year + 1900, t->tm_mon + 1, t->tm_mday);
        
        ratings[ratingCount] = *rating;
        ratingCount++;
        
        // 保存数据
        save_data();
        
        printf("评价成功！\n");
        return 1;
    } else {
        printf("评价数量已达上限！\n");
        return 0;
    }
}

// 查看评价
void view_ratings(int transaction_id) {
    int found = 0;
    printf("===== 交易ID:%d 的评价 =====\n", transaction_id);
    
    for (int i = 0; i < ratingCount; i++) {
        if (ratings[i].transaction_id == transaction_id) {
            // 查找用户名
            char username[20] = "未知用户";
            for (int j = 0; j < userCount; j++) {
                if (users[j].user_id == ratings[i].user_id) {
                    strcpy(username, users[j].username);
                    break;
                }
            }
            
            printf("评价ID: %d\n", ratings[i].rating_id);
            printf("用户: %s\n", username);
            printf("评分: %d星\n", ratings[i].score);
            printf("评价: %s\n", ratings[i].comment);
            printf("日期: %s\n", ratings[i].date);
            printf("--------------------\n");
            found = 1;
        }
    }
    
    if (!found) {
        printf("该交易暂无评价！\n");
    }
}

// 充值余额
void add_balance(int user_id, float amount) {
    if (currentUserId == -1) {
        printf("请先登录！\n");
        return;
    }
    
    if (amount <= 0) {
        printf("充值金额必须大于0！\n");
        return;
    }
    
    for (int i = 0; i < userCount; i++) {
        if (users[i].user_id == user_id) {
            users[i].balance += amount;
            
            // 保存数据
            save_data();
            
            printf("充值成功！当前余额：%.2f\n", users[i].balance);
            return;
        }
    }
    
    printf("用户不存在！\n");
}

// 查看用户信息
void view_user_info(int user_id) {
    if (currentUserId == -1) {
        printf("请先登录！\n");
        return;
    }
    
    for (int i = 0; i < userCount; i++) {
        if (users[i].user_id == user_id) {
            printf("===== 用户信息 =====\n");
            printf("用户ID: %d\n", users[i].user_id);
            printf("用户名: %s\n", users[i].username);
            printf("联系方式: %s\n", users[i].contact);
            printf("账户余额: %.2f\n", users[i].balance);
            printf("积分: %d\n", users[i].points);
            return;
        }
    }
    
    printf("用户不存在！\n");
}

// 显示主菜单
void show_main_menu() {
    printf("\n===== 校园二手交易平台 =====\n");
    printf("1. 用户注册\n");
    printf("2. 用户登录\n");
    printf("3. 浏览商品\n");
    printf("4. 搜索商品\n");
    printf("5. 退出系统\n");
    printf("请选择操作: ");
}

// 显示用户菜单
void show_user_menu() {
    printf("\n===== 用户菜单 =====\n");
    printf("1. 浏览商品\n");
    printf("2. 搜索商品\n");
    printf("3. 发布商品\n");
    printf("4. 我的商品\n");
    printf("5. 查看商品留言\n");
    printf("6. 留言询问\n");
    printf("7. 回复留言\n");
    printf("8. 收藏商品\n");
    printf("9. 查看收藏\n");
    printf("10. 购买商品\n");
    printf("11. 查看交易记录\n");
    printf("12. 评价商品\n");
    printf("13. 查看评价\n");
    printf("14. 账户充值\n");
    printf("15. 查看个人信息\n");
    printf("16. 退出登录\n");
    printf("请选择操作: ");
}

// 主函数
int main() {
    // 加载数据
    load_data();
    //choice是选项
    int choice;
    char username[20];
    char password[20];
    char keyword[50];
    char category[20];
    int item_id, message_id, transaction_id;
    float amount;
    
    while (1) {
        if (currentUserId == -1) {
            // 未登录状态显示主菜单
            show_main_menu();
            scanf("%d", &choice);
            getchar(); // 消除回车符
            
            switch (choice) {
                case 1: { // 用户注册
                    User newUser;
                    printf("请输入用户名: ");
                    scanf("%19s", newUser.username);
                    printf("请输入密码: ");
                    scanf("%19s", newUser.password);
                    printf("请输入联系方式: ");
                    scanf("%29s", newUser.contact);
                    getchar(); // 消除回车符
                    register_user(&newUser);
                    break;
                }
                case 2: { // 用户登录
                    printf("请输入用户名: ");
                    scanf("%19s", username);
                    printf("请输入密码: ");
                    scanf("%19s", password);
                    getchar(); // 消除回车符
                    login_user(username, password);
                    break;
                }
                case 3: // 浏览商品
                    browse_items();
                    break;
                case 4: { // 搜索商品
                    printf("请输入搜索关键词: ");
                    scanf("%49s", keyword);
                    getchar(); // 消除回车符
                    search_items(keyword);
                    break;
                }
                case 5: // 退出系统
                    printf("感谢使用校园二手交易平台，再见！\n");
                    return 0;
                default:
                    printf("无效的选择，请重新输入！\n");
            }
        } else {
            // 已登录状态显示用户菜单
            show_user_menu();
            scanf("%d", &choice);
            getchar(); // 消除回车符
            
            switch (choice) {
                case 1: // 浏览商品
                    browse_items();
                    break;
                case 2: { // 搜索商品
                    printf("请输入搜索关键词: ");
                    scanf("%49s", keyword);
                    getchar(); // 消除回车符
                    search_items(keyword);
                    break;
                }
                case 3: { // 发布商品
                    Item newItem;
                    printf("请输入商品名称: ");
                    scanf("%49s", newItem.name);
                    printf("请输入商品描述: ");
                    getchar(); // 消除回车符
                    //fgets(字符数组，字符数组的大小，stdin（标准）)，函数可以获取空格
                    fgets(newItem.description, 200, stdin);
                    //strcspn()函数可以去除字符串中的换行符
                    newItem.description[strcspn(newItem.description, "\n")] = 0; // 去除换行符
                    printf("请输入商品价格: ");
                    scanf("%f", &newItem.price);
                    printf("请输入商品分类: ");
                    scanf("%19s", newItem.category);
                    getchar(); // 消除回车符
                    post_item(&newItem);
                    break;
                }
                case 4: // 我的商品
                    view_my_items(currentUserId);
                    break;
                case 5: { // 查看商品留言
                    printf("请输入商品ID: ");
                    scanf("%d", &item_id);
                    getchar(); // 消除回车符
                    view_item_messages(item_id);
                    break;
                }
                case 6: { // 留言询问
                    Message newMessage;
                    printf("请输入商品ID: ");
                    scanf("%d", &newMessage.item_id);
                    printf("请输入留言内容: ");
                    getchar(); // 消除回车符
                    fgets(newMessage.content, 200, stdin);
                    newMessage.content[strcspn(newMessage.content, "\n")] = 0; // 去除换行符
                    leave_message(&newMessage);
                    break;
                }
                case 7: { // 回复留言
                    char reply[200];
                    printf("请输入留言ID: ");
                    scanf("%d", &message_id);
                    printf("请输入回复内容: ");
                    getchar(); // 消除回车符
                    fgets(reply, 200, stdin);
                    reply[strcspn(reply, "\n")] = 0; // 去除换行符
                    reply_to_message(message_id, reply);
                    break;
                }
                case 8: { // 收藏商品
                    printf("请输入要收藏的商品ID: ");
                    scanf("%d", &item_id);
                    getchar(); // 消除回车符
                    add_to_favorites(currentUserId, item_id);
                    break;
                }
                case 9: // 查看收藏
                    view_favorites(currentUserId);
                    break;
                case 10: { // 购买商品
                    printf("请输入要购买的商品ID: ");
                    scanf("%d", &item_id);
                    getchar(); // 消除回车符
                    buy_item(currentUserId, item_id);
                    break;
                }
                case 11: // 查看交易记录
                    view_transactions(currentUserId);
                    break;
                case 12: { // 评价商品
                    Rating newRating;
                    printf("请输入交易ID: ");
                    scanf("%d", &newRating.transaction_id);
                    printf("请输入评分(1-5): ");
                    scanf("%d", &newRating.score);
                    if (newRating.score < 1 || newRating.score > 5) {
                        printf("评分必须在1-5之间！\n");
                        getchar(); // 消除回车符
                        break;
                    }
                    printf("请输入评价内容: ");
                    getchar(); // 消除回车符
                    fgets(newRating.comment, 200, stdin);
                    newRating.comment[strcspn(newRating.comment, "\n")] = 0; // 去除换行符
                    add_rating(&newRating);
                    break;
                }
                case 13: { // 查看评价
                    printf("请输入交易ID: ");
                    scanf("%d", &transaction_id);
                    getchar(); // 消除回车符
                    view_ratings(transaction_id);
                    break;
                }
                case 14: { // 账户充值
                    printf("请输入充值金额: ");
                    scanf("%f", &amount);
                    getchar(); // 消除回车符
                    add_balance(currentUserId, amount);
                    break;
                }
                case 15: // 查看个人信息
                    view_user_info(currentUserId);
                    break;
                case 16: // 退出登录
                    currentUserId = -1;
                    printf("已退出登录！\n");
                    break;
                default:
                    printf("无效的选择，请重新输入！\n");
            }
        }
    }
    
    return 0;
}