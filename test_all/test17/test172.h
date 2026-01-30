#define  __TEST172__H

typedef struct shap shap_t;
typedef struct rectangle rect_t;

struct shap
{
    int width;
    int height;
    void (*setWidth)(shap_t *p, int width);
    void (*setHeight)(shap_t *p, int height);
};

struct rectangle
{
    shap_t shapTrait;
    int (*getArea)(rect_t *p);
};

// 函数声明
void setWidth(shap_t *p, int width);
void setHeight(shap_t *p, int height);
int getArea(rect_t *p);

// 初始化函数声明
rect_t funcInit(void);
