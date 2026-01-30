#include <stdio.h>
#include "test172.h"

void setWidth(shap_t *p, int width)
{
    p->width = width;
}

void setHeight(shap_t *p, int height)
{
    p->height = height;
}

int getArea(rect_t *p)
{
    return (p->shapTrait.height * p->shapTrait.width);
}

rect_t funcInit(void)
{
    rect_t rect;
    rect.shapTrait.width = 0;
    rect.shapTrait.height = 0;
    rect.shapTrait.setWidth = setWidth;
    rect.shapTrait.setHeight = setHeight;
    rect.getArea = getArea;
    
    return rect;
}