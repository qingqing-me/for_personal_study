#include<stdio.h>
#include<string.h>
#define MAX_PERSONNEL 100  // 定义最大人员数量

// 经理结构体定义
typedef struct{
    char name[50];          // 经理姓名
    int id;                 // 员工编号
    int fixed_salary;       // 固定工资
    int monthly_salary;     // 月薪
}Manager;

// 兼职技术人员结构体定义
typedef struct{
    char name[50];          // 技术人员姓名
    int id;                 // 员工编号
    int work_hours;         // 工作小时数
    int hourly_wage;        // 时薪
    int monthly_salary;     // 月薪
}PartTimeTechnician;

// 兼职销售人员结构体定义
typedef struct{
    char name[50];          // 销售员姓名
    int id;                 // 员工编号
    int sales_amount;       // 销售额
    float commission_rate;  // 提成比例
    int monthly_salary;     // 月薪
}PartTimeSalesman;

// 全局变量定义
Manager managers[MAX_PERSONNEL];                // 经理数组
PartTimeTechnician technicians[MAX_PERSONNEL];  // 技术人员数组
PartTimeSalesman salesmen[MAX_PERSONNEL];       // 销售员数组

int manager_count = 0;      // 经理数量计数器
int technician_count = 0;   // 技术人员数量计数器
int salesman_count = 0;     // 销售员数量计数器
int current_id = 1000;      // 当前员工编号，从1000开始

// ========== 工资计算函数 ==========

/**
 * 计算经理月薪
 * @param m 经理指针
 */
void calculate_manager_salary(Manager *m){
    m->monthly_salary = m->fixed_salary;  // 经理月薪等于固定工资
}

/**
 * 计算技术人员月薪
 * @param t 技术人员指针
 */
void calculate_technician_salary(PartTimeTechnician *t){
    t->monthly_salary = t->work_hours * t->hourly_wage;  // 月薪 = 工时 × 时薪
}

/**
 * 计算销售员月薪
 * @param s 销售员指针
 */
void calculate_salesman_salary(PartTimeSalesman *s){
    s->monthly_salary = (int)(s->sales_amount * s->commission_rate);  // 月薪 = 销售额 × 提成比例
}

// ========== 存在性检查函数 ==========

/**
 * 检查经理是否存在
 * @param name 要检查的姓名
 * @return 存在返回1，不存在返回0
 */
int is_manager_exists(char *name){
    for(int i=0;i<manager_count;i++){
        if(strcmp(managers[i].name,name)==0){
            return 1;  // 找到同名经理
        }
    }
    return 0;  // 未找到同名经理
}

/**
 * 检查销售员是否存在
 * @param name 要检查的姓名
 * @return 存在返回1，不存在返回0
 */
int is_salesman_exists(char *name){
    for(int i=0;i<salesman_count;i++){
        if(strcmp(salesmen[i].name,name)==0)
            return 1;  // 找到同名销售员
    }
    return 0;  // 未找到同名销售员
}

/**
 * 检查技术人员是否存在
 * @param name 要检查的姓名
 * @return 存在返回1，不存在返回0
 */
int is_technician_exists(char *name){
    for(int i=0;i<technician_count;i++){
        if(strcmp(technicians[i].name,name)==0)
            return 1;  // 找到同名技术人员
    }
    return 0;  // 未找到同名技术人员
}

// ========== 添加功能函数 ==========

/**
 * 添加经理
 */
void add_manager(){
    char name[50];  
    printf("请输入经理名称：");
    scanf("%s",name);

    // 检查经理是否已存在
    if(is_manager_exists(name)){
        printf("该经理已存在\n");
        return;  // 如果已存在，直接返回
    }

    // 创建新经理并初始化
    Manager m;
    strcpy(m.name,name);        // 复制姓名
    m.id=++current_id;          // 分配新编号（自增）
    m.fixed_salary = 8000;      // 设置默认固定工资
    calculate_manager_salary(&m); // 计算月薪

    // 将新经理添加到数组
    managers[manager_count++]=m;
    printf("经理添加成功！编号为：%d\n",m.id);
}

/**
 * 添加兼职技术人员
 */
void add_technician(){
    char name[50];  
    printf("请输入兼职技术人员姓名：");
    scanf("%s",name);

    // 检查技术人员是否已存在
    if(is_technician_exists(name)){
        printf("该兼职技术人员已存在！\n");
        return;
    }

    // 创建新技术人员并初始化
    PartTimeTechnician t;
    strcpy(t.name,name);        // 复制姓名
    t.id = ++current_id;        // 分配新编号
    printf("请输入工作小时数：");
    scanf("%d",&t.work_hours);  // 输入工作小时数
    t.hourly_wage = 100;        // 设置默认时薪
    calculate_technician_salary(&t); // 计算月薪
    
    // 将新技术人员添加到数组
    technicians[technician_count++]=t;
    printf("兼职技术人员添加成功！编号：%d\n",t.id);
}

/**
 * 添加兼职销售员
 */
void add_salesman(){
    char name[50]; 
    printf("请输入兼职销售员姓名：");
    scanf("%s",name);

    // 检查销售员是否已存在
    if(is_salesman_exists(name)){
        printf("该兼职销售员已存在！\n");
        return;
    }
    
    // 创建新销售员并初始化
    PartTimeSalesman s;
    strcpy(s.name,name);            // 复制姓名
    s.id=++current_id;              // 分配新编号
    printf("请输入销售额：");
    scanf("%d", &s.sales_amount);   // 输入销售额
    s.commission_rate = 0.04f;      // 设置默认提成比例（4%）
    calculate_salesman_salary(&s);  // 计算月薪

    // 将新销售员添加到数组
    salesmen[salesman_count++] = s;
    printf("兼职销售员添加成功！编号：%d\n",s.id);
}

// ========== 删除功能函数 ==========

/**
 * 删除经理
 */
void delete_manager(){
    char name[50];  
    printf("请输入要删除的经理姓名:");
    scanf("%s",name);
    
    // 遍历经理数组查找目标
    for(int i=0;i<manager_count;i++){
        if(strcmp(managers[i].name, name) == 0){  
            char confirm[10];  
            printf("确定要删除经理%s吗?\n<Yes,No>",name);
            scanf("%s",confirm);

            // 确认删除操作
            if(strcmp(confirm, "Yes") == 0){  
                // 将后面的元素前移，覆盖要删除的元素
                for(int j=i;j<manager_count-1;j++){
                    managers[j]=managers[j+1];
                }
                manager_count--;  // 减少经理数量
                printf("删除成功!\n");
            }else{
                printf("取消删除。\n");
            }
            return;  // 找到并处理完毕，直接返回
        }
    }
    printf("未找到这名经理！\n");  // 遍历完仍未找到
}

/**
 * 删除兼职技术人员
 */
void delete_technician(){
    char name[50];  
    printf("请输入要删除的兼职技术人员：");
    scanf("%s",name);

    // 遍历技术人员数组查找目标
    for(int i=0;i<technician_count;i++){
        if(strcmp(technicians[i].name, name) == 0){  
            char confirm[10];  
            printf("确定要删除兼职技术人员%s吗?\n<Yes,No>",name);
            scanf("%s",confirm);

            // 确认删除操作
            if(strcmp(confirm, "Yes") == 0){  
                // 将后面的元素前移
                for(int j=i;j<technician_count-1;j++){
                    technicians[j]=technicians[j+1];
                }
                technician_count--;  // 减少技术人员数量
                printf("删除成功！\n");
            }else{
                printf("取消删除。\n");
            }
            return;
        } 
    }
    printf("未找到该兼职技术人员!\n");
}

/**
 * 删除兼职销售员
 */
void delete_saleman(){
    char name[50];  
    printf("请输入要删除的兼职销售员:");
    scanf("%s",name);

    // 遍历销售员数组查找目标
    for(int i=0;i<salesman_count;i++){
        if(strcmp(salesmen[i].name, name) == 0){  
            char confirm[10];  
            printf("确定要删除兼职销售员%s吗?\n<Yes,No>",name);
            scanf("%s",confirm);
            
            // 确认删除操作
            if(strcmp(confirm, "Yes") == 0){  
                // 将后面的元素前移
                for(int j=i;j<salesman_count-1;j++){  
                    salesmen[j]=salesmen[j+1];
                }
                salesman_count--;  // 减少销售员数量
                printf("删除成功！\n");
            }else{
                printf("取消删除。\n");
            }
            return;
        }
    }
    printf("未找到该兼职销售员！\n");
}

// ========== 修改功能函数 ==========

/**
 * 修改经理信息
 */
void modify_manager(){
    char name[50];  
    printf("请输入要修改的经理：");
    scanf("%s",name);

    // 查找要修改的经理
    for(int i=0;i<manager_count;i++){
        if(strcmp(managers[i].name, name) == 0){  
            char choice[10];  
            char new_name[50];  
            int new_fixed_salary;

            // 显示当前信息
            printf("当前信息：编号[%d]\n姓名[%s]\n",managers[i].id,
                managers[i].name);

            // 询问是否修改姓名
            printf("是否修改姓名？\n<Yes,No>");
            scanf("%s",choice);
            if(strcmp(choice, "Yes") == 0){  
                printf("请输入新姓名:");
                scanf("%s",new_name);

                // 检查新姓名是否与其他人冲突
                if(strcmp(new_name,managers[i].name)!=0 &&
                is_manager_exists(new_name)){
                    printf("修改失败，该姓名已存在。\n");
                    return;
                }
                strcpy(managers[i].name,new_name);  // 更新姓名
            }

            // 询问是否修改基本工资
            printf("是否修改基本工资\n<Yes,No>");
            scanf("%s",choice);
            if(strcmp(choice, "Yes") == 0){  
                printf("请输入新的基本工资：");
                scanf("%d",&new_fixed_salary);
                managers[i].fixed_salary = new_fixed_salary;  // 更新基本工资
                calculate_manager_salary(&managers[i]);  // 重新计算月薪
            }

            printf("经理信息修改成功！\n");
            return;
        }
    }
    printf("未找到该经理\n");
}

/**
 * 修改兼职技术人员信息
 */
void modify_technician(){
    char name[50];  
    printf("请输入要修改的兼职技术人员名字：");
    scanf("%s",name);

    // 查找要修改的技术人员
    for(int i=0;i<technician_count;i++){
        if(strcmp(technicians[i].name, name) == 0){  
            char choice[10];  
            char new_name[50];  
            int new_hours;
            int new_hourly_wage;

            // 显示当前完整信息
            printf("当前信息：编号[%d]\n姓名[%s]\n工时[%d]\n时薪[%d]\n工资[%d]\n",
                   technicians[i].id,technicians[i].name,
                   technicians[i].work_hours,
                   technicians[i].hourly_wage,
                   technicians[i].monthly_salary);

            // 询问是否修改姓名
            printf("是否要修改姓名?\n<Yes,No>");
            scanf("%s",choice);
            if(strcmp(choice, "Yes") == 0){  
                printf("请输入新姓名：");
                scanf("%s",new_name);
                // 检查姓名冲突
                if(strcmp(new_name,technicians[i].name)!=0 &&
                is_technician_exists(new_name)){
                    printf("修改失败！该姓名已存在\n");
                    return;
                }
                strcpy(technicians[i].name,new_name);  // 更新姓名
            }

            // 询问是否修改工作时长
            printf("是否修改工作时长？\n<Yes,No>");
            scanf("%s",choice);
            if(strcmp(choice, "Yes") == 0){ 
                printf("请输入新工时:");
                scanf("%d",&new_hours);
                technicians[i].work_hours = new_hours;  // 更新工时
            }

            // 询问是否修改时薪
            printf("是否修改时薪?\n<Yes,No>");
            scanf("%s",choice);
            if(strcmp(choice, "Yes") == 0){  
                printf("请输入新时薪：");
                scanf("%d",&new_hourly_wage);
                technicians[i].hourly_wage = new_hourly_wage;  // 更新时薪
            }

            calculate_technician_salary(&technicians[i]);  // 重新计算月薪

            printf("兼职技术人员信息修改成功!\n");
            return;
        }
    }
    printf("未找到该兼职技术人员！\n");
}

/**
 * 修改兼职销售人员信息
 */
void modify_salesman(){
    char name[50];  
    printf("请输入要修改的兼职销售人员名字：");
    scanf("%s",name);

    // 查找要修改的销售员
    for(int i=0;i<salesman_count;i++){
        if(strcmp(salesmen[i].name, name) == 0){  
            char choice[10];  
            char new_name[50];  
            int new_sales;
            float new_commission_rate;

            // 显示当前完整信息
            printf("当前信息：编号[%d]\n姓名[%s]\n销售额[%d]\n提成[%.2f]\n工资[%d]\n",
                   salesmen[i].id,salesmen[i].name,salesmen[i].sales_amount,
                   salesmen[i].commission_rate,salesmen[i].monthly_salary);

            // 询问是否修改姓名
            printf("是否要修改姓名?\n<Yes,No>");
            scanf("%s",choice);
            if(strcmp(choice, "Yes") == 0){  
                printf("请输入新姓名：");
                scanf("%s",new_name);
                // 检查姓名冲突
                if(strcmp(new_name,salesmen[i].name)!=0 && is_salesman_exists(new_name)){
                    printf("修改失败！该姓名已存在\n");
                    return;
                }
                strcpy(salesmen[i].name,new_name);  // 更新姓名
            }

            // 询问是否修改销售额
            printf("是否修改销售额？\n<Yes,No>");
            scanf("%s",choice);
            if(strcmp(choice, "Yes") == 0){  
                printf("请输入新销售额:");
                scanf("%d",&new_sales);
                salesmen[i].sales_amount = new_sales;  // 更新销售额
            }

            // 询问是否修改提成比例
            printf("是否修改提成?\n<Yes,No>");
            scanf("%s",choice);
            if(strcmp(choice, "Yes") == 0){  
                printf("请输入新提成：");
                scanf("%f",&new_commission_rate);
                salesmen[i].commission_rate = new_commission_rate;  // 更新提成比例
            }

            calculate_salesman_salary(&salesmen[i]);  // 重新计算月薪
            
            printf("兼职销售人员信息修改成功!\n");
            return;
        }
    }
    printf("未找到该兼职销售人员！\n");
}

// ========== 查询功能函数 ==========

/**
 * 查询人员信息
 */
void search_person(){
    char name[50];  
    printf("请输入要查询的人员姓名:");
    scanf("%s",name);

    // 在经理数组中查找
    for(int i=0;i<manager_count;i++){
        if(strcmp(managers[i].name, name) == 0){  
            printf("查询结果：\n职位:经理\n编号:%d\n姓名:%s\n月薪:%d\n",
                   managers[i].id,managers[i].name,
                   managers[i].monthly_salary);
            return;
        }
    }

    // 在技术人员数组中查找
    for(int i=0;i<technician_count;i++){
        if(strcmp(technicians[i].name, name) == 0){  
            printf("查询结果：\n职位:兼职技术人员\n编号:%d\n姓名:%s\n工时:%d\n月薪:%d\n",
                   technicians[i].id,technicians[i].name,
                   technicians[i].work_hours,
                   technicians[i].monthly_salary);
            return;
        }
    }

    // 在销售员数组中查找
    for(int i=0;i<salesman_count;i++){
        if(strcmp(salesmen[i].name, name) == 0){  
            printf("查询结果：\n职位:兼职销售人员\n编号:%d\n姓名:%s\n销售额:%d\n月薪:%d\n",
                   salesmen[i].id,salesmen[i].name,salesmen[i].sales_amount,
                   salesmen[i].monthly_salary);
            return;
        }
    }

    printf("未找到该人员！\n");  // 所有数组中均未找到
}

// ========== 显示功能函数 ==========

/**
 * 显示所有人员信息
 */
void display_all(){
    printf("所有的经理信息:\n");
    for(int i=0;i<manager_count;i++){
        printf("编号:%d\n姓名:%s\n职位:经理\n月薪:%d\n\n",
               managers[i].id,managers[i].name,
               managers[i].monthly_salary);
    }

    printf("所有兼职技术人员信息:\n");
    for(int i=0;i<technician_count;i++){
        printf("编号:%d\n姓名:%s\n职位:兼职技术人员\n月薪:%d\n\n",
               technicians[i].id,technicians[i].name,
               technicians[i].monthly_salary);
    }

    printf("所有兼职销售人员信息:\n");
    for(int i=0;i<salesman_count;i++){
        printf("编号:%d\n姓名:%s\n职位:兼职销售人员\n月薪:%d\n\n",
               salesmen[i].id,salesmen[i].name,salesmen[i].monthly_salary);
    }
}

// ========== 用户界面函数 ==========

/**
 * 显示主菜单
 */
void menu(){
    printf("\n");
    printf("============================================\n");
    printf("0.退出系统\n");
    printf("1.添加经理\n");
    printf("2.添加兼职技术人员\n");
    printf("3.添加兼职销售人员\n");
    printf("4.查询人员信息\n");
    printf("5.修改经理信息\n");
    printf("6.修改兼职技术人员信息\n");
    printf("7.修改兼职销售人员信息\n");
    printf("8.删除经理\n");
    printf("9.删除兼职技术人员\n");
    printf("10.删除兼职销售人员\n");
    printf("11.显示所有人员信息\n");
    printf("============================================\n");
    printf("请选择操作(0-11):");
}

// ========== 主函数 ==========

/**
 * 程序主入口
 */
int main(){
    int choice;  // 用户选择

    printf("欢迎使用小型公司人员信息管理系统!\n");

    // 主循环
    do{
        menu();           // 显示菜单
        scanf("%d",&choice);  // 获取用户输入

        // 根据用户选择执行相应功能
        switch (choice){
        case 1:
            add_manager();      // 添加经理
            break;
        case 2:
            add_technician();   // 添加技术人员
            break;
        case 3:
            add_salesman();     // 添加销售员
            break;
        case 4:
            search_person();    // 查询人员
            break;
        case 5:
            modify_manager();   // 修改经理信息
            break;
        case 6:
            modify_technician(); // 修改技术人员信息
            break;
        case 7:
            modify_salesman();  // 修改销售员信息
            break;
        case 8:
            delete_manager();   // 删除经理
            break;
        case 9:
            delete_technician(); // 删除技术人员
            break;
        case 10:
            delete_saleman();   // 删除销售员
            break;
        case 11:
            display_all();      // 显示所有信息
            break;
        case 0:
            printf("感谢使用，再见！\n");  // 退出系统
            break;
        default:
            printf("无效选择，请重新输入！\n");  // 错误输入处理
        }
    }while(choice!=0);  // 当选择不为0时继续循环

    return 0;  // 程序正常退出
}
