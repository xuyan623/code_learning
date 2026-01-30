#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <stdbool.h>
#include <unistd.h>

// 定义技能卡类型
typedef enum {
    FOOL,      // 愚者
    TOWER,     // 塔
    HANGED_MAN,// 倒吊人
    LOVERS,    // 恋人
    JUSTICE,   // 正义
    DEATH,     // 死神
    ANGEL,     // 天使
    WORLD      // 世界
} SkillCard;

// 定义卡牌类型
typedef enum {
    NUMBER_CARD,
    SKILL_CARD
} CardType;

// 定义卡牌结构
typedef struct {
    CardType type;
    union {
        int number;      // 数字卡的值
        SkillCard skill; // 技能卡类型
    } value;
    int cd;              // 技能CD
    bool is_used;        // 是否已使用
} Card;

// 定义玩家结构
typedef struct {
    Card hand_cards[10];    // 手牌
    int hand_count;         // 手牌数量
    Card skill_card;        // 当前持有的技能卡
    bool has_skill_card;    // 是否有技能卡
} Player;

// 定义游戏区域
typedef struct {
    Card discard_pile[100]; // 弃牌堆
    int discard_top;        // 弃牌堆顶部索引
    Card battle_field[2];   // 对战区（每方一张）
    bool battle_set[2];     // 是否已设置对战卡
    Card skill_pile[20];    // 技能牌堆
    int skill_top;          // 技能牌堆顶部索引
    int skill_count;        // 技能牌数量
} GameArea;

// 全局变量
Player players[2];
GameArea game_area;
int current_player = 0;

// 清屏函数（跨平台）
void clear_screen() {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

// 初始化技能卡
void init_skill_card(Card *card, SkillCard skill) {
    card->type = SKILL_CARD;
    card->value.skill = skill;
    card->is_used = false;
    
    switch(skill) {
        case FOOL: card->cd = 0; break;
        case TOWER: card->cd = 1; break;
        case HANGED_MAN: card->cd = 2; break;
        case LOVERS: card->cd = 3; break;
        case JUSTICE: card->cd = 4; break;
        case DEATH: card->cd = 5; break;
        case ANGEL: card->cd = 6; break;
        case WORLD: card->cd = 7; break;
    }
}

// 获取技能卡名称
const char* get_skill_name(SkillCard skill) {
    switch(skill) {
        case FOOL: return "愚者";
        case TOWER: return "塔";
        case HANGED_MAN: return "倒吊人";
        case LOVERS: return "恋人";
        case JUSTICE: return "正义";
        case DEATH: return "死神";
        case ANGEL: return "天使";
        case WORLD: return "世界";
        default: return "未知";
    }
}

// 初始化游戏
void init_game() {
    // 初始化随机数种子
    srand(time(NULL));
    
    // 初始化玩家
    for (int i = 0; i < 2; i++) {
        players[i].hand_count = 10;
        players[i].has_skill_card = false;
        
        // 初始化手牌（数字1-10）
        for (int j = 0; j < 10; j++) {
            players[i].hand_cards[j].type = NUMBER_CARD;
            players[i].hand_cards[j].value.number = j + 1;
        }
    }
    
    // 初始化游戏区域
    game_area.discard_top = -1;
    game_area.skill_top = -1;
    game_area.skill_count = 0;
    game_area.battle_set[0] = false;
    game_area.battle_set[1] = false;
    
    // 初始化技能牌堆（每种技能卡2张，共16张）
    for (int i = 0; i < 2; i++) {
        for (int s = FOOL; s <= WORLD; s++) {
            Card card;
            init_skill_card(&card, s);
            game_area.skill_pile[++game_area.skill_top] = card;
            game_area.skill_count++;
        }
    }
    
    // 洗技能牌堆
    for (int i = 0; i < game_area.skill_count; i++) {
        int j = rand() % game_area.skill_count;
        Card temp = game_area.skill_pile[i];
        game_area.skill_pile[i] = game_area.skill_pile[j];
        game_area.skill_pile[j] = temp;
    }
    
    // 每位玩家抽取一张技能卡
    for (int i = 0; i < 2; i++) {
        if (game_area.skill_count > 0) {
            players[i].skill_card = game_area.skill_pile[game_area.skill_top--];
            game_area.skill_count--;
            players[i].has_skill_card = true;
        }
    }
}

// 打印卡牌信息
void print_card(Card card) {
    if (card.type == NUMBER_CARD) {
        printf("数字卡 %d", card.value.number);
    } else {
        printf("%s", get_skill_name(card.value.skill));
        printf(" (CD: %d)", card.cd);
    }
}

// 打印玩家状态
void print_player_status(int player_id) {
    printf("\n玩家 %d 的状态:\n", player_id + 1);
    printf("手牌: ");
    for (int i = 0; i < players[player_id].hand_count; i++) {
        printf("%d ", players[player_id].hand_cards[i].value.number);
    }
    
    printf("\n技能卡: ");
    if (players[player_id].has_skill_card) {
        print_card(players[player_id].skill_card);
    } else {
        printf("无");
    }
    printf("\n");
}

// 打印游戏状态
void print_game_status() {
    printf("\n=== 游戏状态 ===\n");
    
    // 打印对战区
    printf("对战区: ");
    for (int i = 0; i < 2; i++) {
        if (game_area.battle_set[i]) {
            printf("玩家%d: ", i+1);
            print_card(game_area.battle_field[i]);
            printf(" | ");
        } else {
            printf("玩家%d: 未设置 | ", i+1);
        }
    }
    printf("\n");
    
    // 打印弃牌堆
    printf("弃牌堆顶部: ");
    if (game_area.discard_top >= 0) {
        print_card(game_area.discard_pile[game_area.discard_top]);
    } else {
        printf("空");
    }
    printf("\n");
}

// 检查是否可以使用技能卡
bool can_use_skill(int player_id) {
    if (!players[player_id].has_skill_card) return false;
    if (players[player_id].skill_card.is_used) return false;
    
    // 检查CD条件（弃牌堆顶部有足够数量的卡牌）
    int cd_needed = players[player_id].skill_card.cd;
    if (cd_needed > 0 && game_area.discard_top + 1 < cd_needed) return false;
    
    return true;
}

// 使用愚者技能
void use_fool(int player_id) {
    printf("愚者技能发动！\n");
    
    // 将愚者卡放入技能牌堆底部
    for (int i = game_area.skill_top; i >= 0; i--) {
        game_area.skill_pile[i+1] = game_area.skill_pile[i];
    }
    game_area.skill_pile[0] = players[player_id].skill_card;
    game_area.skill_top++;
    game_area.skill_count++;
    
    // 抽取一张新的技能卡
    if (game_area.skill_count > 0) {
        players[player_id].skill_card = game_area.skill_pile[game_area.skill_top--];
        game_area.skill_count--;
        printf("抽取了新技能卡: ");
        print_card(players[player_id].skill_card);
        printf("\n");
    } else {
        players[player_id].has_skill_card = false;
        printf("技能牌堆已空，无法抽取新技能卡\n");
    }
}

// 使用塔技能
void use_tower(int player_id) {
    printf("塔技能发动！\n");
    
    // 弃置其他比对卡
    for (int i = 0; i < 2; i++) {
        if (game_area.battle_set[i]) {
            game_area.discard_pile[++game_area.discard_top] = game_area.battle_field[i];
            game_area.battle_set[i] = false;
            printf("弃置了玩家%d的对战卡\n", i+1);
        }
    }
    
    // 将此卡作为比对卡打出
    game_area.battle_field[player_id] = players[player_id].skill_card;
    game_area.battle_set[player_id] = true;
    printf("将塔技能卡作为对战卡打出\n");
    
    // 将技能卡标记为已使用
    players[player_id].skill_card.is_used = true;
}

// 使用倒吊人技能
void use_hanged_man(int player_id) {
    printf("倒吊人技能发动！\n");
    
    int opponent = 1 - player_id;
    
    // 双方明牌交换两张手卡或比对卡
    printf("选择交换的卡牌类型:\n");
    printf("1. 手牌\n");
    printf("2. 对战区卡牌\n");
    
    int choice;
    scanf("%d", &choice);
    
    if (choice == 1) {
        // 交换手牌
        printf("你的手牌: ");
        for (int i = 0; i < players[player_id].hand_count; i++) {
            printf("%d:%d ", i+1, players[player_id].hand_cards[i].value.number);
        }
        printf("\n选择两张要交换的手牌(输入序号,用空格分隔): ");
        
        int card1, card2;
        scanf("%d %d", &card1, &card2);
        card1--; card2--;
        
        if (card1 >= 0 && card1 < players[player_id].hand_count &&
            card2 >= 0 && card2 < players[opponent].hand_count) {
            // 交换手牌
            Card temp = players[player_id].hand_cards[card1];
            players[player_id].hand_cards[card1] = players[opponent].hand_cards[card2];
            players[opponent].hand_cards[card2] = temp;
            printf("交换成功！\n");
        } else {
            printf("无效的选择！\n");
        }
    } else {
        // 交换对战区卡牌
        if (game_area.battle_set[player_id] && game_area.battle_set[opponent]) {
            Card temp = game_area.battle_field[player_id];
            game_area.battle_field[player_id] = game_area.battle_field[opponent];
            game_area.battle_field[opponent] = temp;
            printf("交换对战区卡牌成功！\n");
        } else {
            printf("双方对战区都必须有卡牌才能交换！\n");
        }
    }
    
    // 将技能卡放入弃牌堆
    game_area.discard_pile[++game_area.discard_top] = players[player_id].skill_card;
    players[player_id].has_skill_card = false;
}

// 使用恋人技能
void use_lovers(int player_id) {
    printf("恋人技能发动！\n");
    
    // 回收弃牌堆一张数字卡
    bool found = false;
    for (int i = game_area.discard_top; i >= 0; i--) {
        if (game_area.discard_pile[i].type == NUMBER_CARD) {
            players[player_id].hand_cards[players[player_id].hand_count++] = game_area.discard_pile[i];
            printf("回收了数字卡 %d\n", game_area.discard_pile[i].value.number);
            found = true;
            
            // 从弃牌堆移除该卡
            for (int j = i; j < game_area.discard_top; j++) {
                game_area.discard_pile[j] = game_area.discard_pile[j+1];
            }
            game_area.discard_top--;
            
            break;
        }
    }
    
    if (!found) {
        printf("弃牌堆中没有数字卡！\n");
    }
    
    // 将技能卡放入弃牌堆
    game_area.discard_pile[++game_area.discard_top] = players[player_id].skill_card;
    players[player_id].has_skill_card = false;
}

// 使用正义技能
void use_justice(int player_id) {
    printf("正义技能发动！\n");
    
    int opponent = 1 - player_id;
    
    // 对方必须把合计大小超过三的一个或多个卡牌弃置
    printf("玩家 %d 必须弃置合计大小超过3的卡牌\n", opponent + 1);
    printf("你的手牌: ");
    for (int i = 0; i < players[opponent].hand_count; i++) {
        printf("%d:%d ", i+1, players[opponent].hand_cards[i].value.number);
    }
    printf("\n选择要弃置的卡牌(输入序号,用空格分隔,以-1结束): ");
    
    int card_index, total = 0;
    int selected_cards[10];
    int selected_count = 0;
    
    while (scanf("%d", &card_index) == 1 && card_index != -1) {
        card_index--;
        if (card_index >= 0 && card_index < players[opponent].hand_count) {
            total += players[opponent].hand_cards[card_index].value.number;
            selected_cards[selected_count++] = card_index;
        }
    }
    
    // 排序选择的卡牌索引（从大到小），以便正确移除
    for (int i = 0; i < selected_count - 1; i++) {
        for (int j = i + 1; j < selected_count; j++) {
            if (selected_cards[i] < selected_cards[j]) {
                int temp = selected_cards[i];
                selected_cards[i] = selected_cards[j];
                selected_cards[j] = temp;
            }
        }
    }
    
    if (total <= 3) {
        printf("弃置的卡牌合计值未超过3，技能无效！\n");
    } else {
        // 移除选择的卡牌
        for (int i = 0; i < selected_count; i++) {
            int idx = selected_cards[i];
            game_area.discard_pile[++game_area.discard_top] = players[opponent].hand_cards[idx];
            
            // 从手牌中移除
            for (int j = idx; j < players[opponent].hand_count - 1; j++) {
                players[opponent].hand_cards[j] = players[opponent].hand_cards[j+1];
            }
            players[opponent].hand_count--;
        }
        printf("成功弃置了%d张卡牌，合计值%d\n", selected_count, total);
    }
    
    // 将技能卡放入弃牌堆
    game_area.discard_pile[++game_area.discard_top] = players[player_id].skill_card;
    players[player_id].has_skill_card = false;
}

// 使用死神技能
void use_death(int player_id) {
    printf("死神技能发动！\n");
    
    int opponent = 1 - player_id;
    
    // 得到对方手卡中一张数字卡
    printf("玩家 %d 的手牌: ", opponent + 1);
    for (int i = 0; i < players[opponent].hand_count; i++) {
        printf("%d:%d ", i+1, players[opponent].hand_cards[i].value.number);
    }
    printf("\n选择要获取的卡牌(输入序号): ");
    
    int card_index;
    scanf("%d", &card_index);
    card_index--;
    
    if (card_index >= 0 && card_index < players[opponent].hand_count) {
        // 将卡牌加入自己的手牌
        players[player_id].hand_cards[players[player_id].hand_count++] = players[opponent].hand_cards[card_index];
        printf("获得了数字卡 %d\n", players[opponent].hand_cards[card_index].value.number);
        
        // 从对方手牌中移除
        for (int j = card_index; j < players[opponent].hand_count - 1; j++) {
            players[opponent].hand_cards[j] = players[opponent].hand_cards[j+1];
        }
        players[opponent].hand_count--;
    } else {
        printf("无效的选择！\n");
    }
    
    // 将技能卡放入弃牌堆
    game_area.discard_pile[++game_area.discard_top] = players[player_id].skill_card;
    players[player_id].has_skill_card = false;
}

// 使用天使技能
void use_angel(int player_id) {
    printf("天使技能发动！\n");
    
    // 回收弃牌堆2张数字不同的数字牌
    int collected = 0;
    int last_number = -1;
    
    for (int i = game_area.discard_top; i >= 0 && collected < 2; i--) {
        if (game_area.discard_pile[i].type == NUMBER_CARD && 
            game_area.discard_pile[i].value.number != last_number) {
            
            players[player_id].hand_cards[players[player_id].hand_count++] = game_area.discard_pile[i];
            printf("回收了数字卡 %d\n", game_area.discard_pile[i].value.number);
            last_number = game_area.discard_pile[i].value.number;
            collected++;
            
            // 从弃牌堆移除该卡
            for (int j = i; j < game_area.discard_top; j++) {
                game_area.discard_pile[j] = game_area.discard_pile[j+1];
            }
            game_area.discard_top--;
        }
    }
    
    if (collected < 2) {
        printf("弃牌堆中没有足够的数字卡！\n");
    }
    
    // 将技能卡放入弃牌堆
    game_area.discard_pile[++game_area.discard_top] = players[player_id].skill_card;
    players[player_id].has_skill_card = false;
}

// 使用世界技能
void use_world(int player_id) {
    printf("世界技能发动！\n");
    
    // 展示技能卡堆顶端两张技能卡
    if (game_area.skill_count < 2) {
        printf("技能卡堆不足两张，技能无效！\n");
        return;
    }
    
    Card card1 = game_area.skill_pile[game_area.skill_top];
    Card card2 = game_area.skill_pile[game_area.skill_top - 1];
    
    printf("展示的技能卡: ");
    print_card(card1);
    printf(" 和 ");
    print_card(card2);
    printf("\n");
    
    // 检查是否包含愚者
    if (card1.value.skill == FOOL || card2.value.skill == FOOL) {
        printf("展示的技能卡中包含愚者，此卡无效并进入弃牌堆顶部\n");
        
        // 所有展示的卡按展示顺序回到技能牌堆的底部
        for (int i = game_area.skill_top - 1; i >= 0; i--) {
            game_area.skill_pile[i+2] = game_area.skill_pile[i];
        }
        game_area.skill_pile[0] = card2;
        game_area.skill_pile[1] = card1;
        game_area.skill_top += 2;
        game_area.skill_count += 2;
        
        // 将此卡放入弃牌堆
        game_area.discard_pile[++game_area.discard_top] = players[player_id].skill_card;
        players[player_id].has_skill_card = false;
        return;
    }
    
    // 检查是否包含塔
    if (card1.value.skill == TOWER) {
        // 塔直接回到技能卡堆的底部
        for (int i = game_area.skill_top; i >= 0; i--) {
            game_area.skill_pile[i+1] = game_area.skill_pile[i];
        }
        game_area.skill_pile[0] = card1;
        game_area.skill_top++;
        game_area.skill_count++;
        
        // 触发第二张卡的技能
        printf("触发第二张卡的技能: ");
        print_card(card2);
        printf("\n");
        
        // 模拟触发第二张卡的技能
        players[player_id].skill_card = card2;
        switch(card2.value.skill) {
            case FOOL: use_fool(player_id); break;
            case TOWER: use_tower(player_id); break;
            case HANGED_MAN: use_hanged_man(player_id); break;
            case LOVERS: use_lovers(player_id); break;
            case JUSTICE: use_justice(player_id); break;
            case DEATH: use_death(player_id); break;
            case ANGEL: use_angel(player_id); break;
            case WORLD: use_world(player_id); break;
        }
    } else if (card2.value.skill == TOWER) {
        // 塔直接回到技能卡堆的底部
        for (int i = game_area.skill_top; i >= 0; i--) {
            game_area.skill_pile[i+1] = game_area.skill_pile[i];
        }
        game_area.skill_pile[0] = card2;
        game_area.skill_top++;
        game_area.skill_count++;
        
        // 触发第一张卡的技能
        printf("触发第一张卡的技能: ");
        print_card(card1);
        printf("\n");
        
        // 模拟触发第一张卡的技能
        players[player_id].skill_card = card1;
        switch(card1.value.skill) {
            case FOOL: use_fool(player_id); break;
            case TOWER: use_tower(player_id); break;
            case HANGED_MAN: use_hanged_man(player_id); break;
            case LOVERS: use_lovers(player_id); break;
            case JUSTICE: use_justice(player_id); break;
            case DEATH: use_death(player_id); break;
            case ANGEL: use_angel(player_id); break;
            case WORLD: use_world(player_id); break;
        }
    } else {
        // 触发这两张卡的技能
        printf("触发第一张卡的技能: ");
        print_card(card1);
        printf("\n");
        
        players[player_id].skill_card = card1;
        switch(card1.value.skill) {
            case FOOL: use_fool(player_id); break;
            case TOWER: use_tower(player_id); break;
            case HANGED_MAN: use_hanged_man(player_id); break;
            case LOVERS: use_lovers(player_id); break;
            case JUSTICE: use_justice(player_id); break;
            case DEATH: use_death(player_id); break;
            case ANGEL: use_angel(player_id); break;
            case WORLD: use_world(player_id); break;
        }
        
        printf("触发第二张卡的技能: ");
        print_card(card2);
        printf("\n");
        
        players[player_id].skill_card = card2;
        switch(card2.value.skill) {
            case FOOL: use_fool(player_id); break;
            case TOWER: use_tower(player_id); break;
            case HANGED_MAN: use_hanged_man(player_id); break;
            case LOVERS: use_lovers(player_id); break;
            case JUSTICE: use_justice(player_id); break;
            case DEATH: use_death(player_id); break;
            case ANGEL: use_angel(player_id); break;
            case WORLD: use_world(player_id); break;
        }
    }
    
    // 将技能卡放入弃牌堆
    game_area.discard_pile[++game_area.discard_top] = players[player_id].skill_card;
    players[player_id].has_skill_card = false;
}

// 使用技能卡
void use_skill_card(int player_id) {
    if (!can_use_skill(player_id)) {
        printf("不能使用技能卡！\n");
        return;
    }
    
    switch(players[player_id].skill_card.value.skill) {
        case FOOL: use_fool(player_id); break;
        case TOWER: use_tower(player_id); break;
        case HANGED_MAN: use_hanged_man(player_id); break;
        case LOVERS: use_lovers(player_id); break;
        case JUSTICE: use_justice(player_id); break;
        case DEATH: use_death(player_id); break;
        case ANGEL: use_angel(player_id); break;
        case WORLD: use_world(player_id); break;
    }
}

// 电脑AI决策
void computer_ai(int player_id) {
    printf("\n电脑正在思考...\n");
    sleep(2); // 模拟思考时间
    
    int opponent = 1 - player_id;
    
    // 简单AI逻辑：30%概率使用技能（如果可以的话）
    if (can_use_skill(player_id) && rand() % 100 < 30) {
        printf("电脑决定使用技能卡: ");
        print_card(players[player_id].skill_card);
        printf("\n");
        use_skill_card(player_id);
        return;
    }
    
    // 70%概率出牌
    if (players[player_id].hand_count > 0) {
        // 随机选择一张手牌
        int card_index = rand() % players[player_id].hand_count;
        game_area.battle_field[player_id] = players[player_id].hand_cards[card_index];
        game_area.battle_set[player_id] = true;
        
        printf("电脑出牌: 数字卡 %d\n", players[player_id].hand_cards[card_index].value.number);
        
        // 从手牌中移除
        for (int j = card_index; j < players[player_id].hand_count - 1; j++) {
            players[player_id].hand_cards[j] = players[player_id].hand_cards[j+1];
        }
        players[player_id].hand_count--;
    } else {
        printf("电脑没有手牌可出！\n");
    }
}

// 进行战斗
void battle() {
    if (!game_area.battle_set[0] || !game_area.battle_set[1]) {
        printf("双方未都设置对战卡，无法战斗！\n");
        return;
    }
    
    int player1_value, player2_value;
    
    // 获取对战卡的值
    if (game_area.battle_field[0].type == NUMBER_CARD) {
        player1_value = game_area.battle_field[0].value.number;
    } else {
        // 如果是塔技能卡，直接获胜
        player1_value = 11; // 设置一个较大的值确保胜利
    }
    
    if (game_area.battle_field[1].type == NUMBER_CARD) {
        player2_value = game_area.battle_field[1].value.number;
    } else {
        // 如果是塔技能卡，直接获胜
        player2_value = 11; // 设置一个较大的值确保胜利
    }
    
    printf("战斗结果: 玩家1:%d vs 玩家2:%d\n", player1_value, player2_value);
    
    if (player1_value > player2_value) {
        // 玩家1获胜
        printf("玩家1获胜！\n");
        
        // 玩家1获得玩家2所出的数字卡
        if (game_area.battle_field[1].type == NUMBER_CARD) {
            players[0].hand_cards[players[0].hand_count++] = game_area.battle_field[1];
            printf("玩家1获得了数字卡 %d\n", game_area.battle_field[1].value.number);
        }
        
        // 玩家1出的卡放到弃牌堆
        game_area.discard_pile[++game_area.discard_top] = game_area.battle_field[0];
    } else if (player2_value > player1_value) {
        // 玩家2获胜
        printf("玩家2获胜！\n");
        
        // 玩家2获得玩家1所出的数字卡
        if (game_area.battle_field[0].type == NUMBER_CARD) {
            players[1].hand_cards[players[1].hand_count++] = game_area.battle_field[0];
            printf("玩家2获得了数字卡 %d\n", game_area.battle_field[0].value.number);
        }
        
        // 玩家2出的卡放到弃牌堆
        game_area.discard_pile[++game_area.discard_top] = game_area.battle_field[1];
    } else {
        // 平局
        printf("平局！\n");
        
        // 两张卡以任意顺序放到弃牌堆
        game_area.discard_pile[++game_area.discard_top] = game_area.battle_field[0];
        game_area.discard_pile[++game_area.discard_top] = game_area.battle_field[1];
    }
    
    // 重置对战区
    game_area.battle_set[0] = false;
    game_area.battle_set[1] = false;
}

// 检查游戏是否结束
bool check_game_end() {
    for (int i = 0; i < 2; i++) {
        if (players[i].hand_count == 0) {
            printf("玩家 %d 的手牌已打完，游戏结束！\n", i + 1);
            printf("玩家 %d 获胜！\n", 2 - i);
            return true;
        }
    }
    return false;
}

// 玩家回合
void player_turn(int player_id) {
    printf("\n--- 玩家 %d 的回合 ---\n", player_id + 1);
    print_player_status(player_id);
    print_game_status();
    
    // 选择行动
    int action;
    printf("选择行动:\n");
    printf("1. 使用技能卡\n");
    printf("2. 设置对战卡\n");
    printf("3. 跳过\n");
    printf("请输入选择: ");
    scanf("%d", &action);
    
    if (action == 1) {
        // 使用技能卡
        use_skill_card(player_id);
    } else if (action == 2) {
        // 设置对战卡
        printf("选择要设置的对战卡(手牌序号 1-%d): ", players[player_id].hand_count);
        int card_index;
        scanf("%d", &card_index);
        card_index--;
        
        if (card_index >= 0 && card_index < players[player_id].hand_count) {
            game_area.battle_field[player_id] = players[player_id].hand_cards[card_index];
            game_area.battle_set[player_id] = true;
            
            printf("出牌: 数字卡 %d\n", players[player_id].hand_cards[card_index].value.number);
            
            // 从手牌中移除
            for (int j = card_index; j < players[player_id].hand_count - 1; j++) {
                players[player_id].hand_cards[j] = players[player_id].hand_cards[j+1];
            }
            players[player_id].hand_count--;
        } else {
            printf("无效的选择！\n");
        }
    } else {
        printf("跳过回合\n");
    }
}

// 主游戏循环
void game_loop() {
    int round = 1;
    
    while (!check_game_end()) {
        clear_screen();
        printf("\n===== 第 %d 回合 =====\n", round);
        
        // 玩家1回合
        player_turn(0);
        
        // 如果双方都设置了对战卡，进行战斗
        if (game_area.battle_set[0] && game_area.battle_set[1]) {
            battle();
        }
        
        if (check_game_end()) break;
        
        // 玩家2（电脑）回合
        computer_ai(1);
        
        // 如果双方都设置了对战卡，进行战斗
        if (game_area.battle_set[0] && game_area.battle_set[1]) {
            battle();
        }
        
        round++;
        
        // 暂停一下，让玩家看清结果
        printf("\n按回车继续...");
        getchar(); // 消耗之前的换行符
        getchar(); // 等待用户按回车
    }
}

int main() {
    printf("欢迎来到卡牌对战游戏！\n");
    init_game();
    game_loop();
    printf("游戏结束，感谢游玩！\n");
    return 0;
}