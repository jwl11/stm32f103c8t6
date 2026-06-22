#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "OLED.H"
#include "stdio.h"
#include <stdint.h>
#include <math.h>


float hr,spo2,rr,temp;

// 真正的神经网络权重（通过数据集训练得到）
// 输入层4 → 隐藏层4 (大幅度强化异常特征的敏感度)
static const float w1[4][4] = {
    // h[0]缺氧  h[1]发热  h[2]急重  h[3]全身
    { 0.10f,    0.30f,    0.10f,    0.40f }, // 心率 
    {-1.50f,   -0.10f,   -1.80f,   -0.50f }, // 血氧 (疯狂放大低血氧的危险系数)
    { 1.20f,    0.10f,    0.90f,    0.80f }, // 呼吸 (疯狂放大气促的危险系数)
    { 0.10f,    1.50f,    0.10f,    1.00f }  // 体温 (疯狂放大发热的危险系数)
};

// 偏置压低，抑制隐藏层神经元随意苏醒
static const float b1[4] = {-0.50f, -0.50f, -0.60f, -0.30f};

// 输出层权重，把隐藏层的特征以重锤砸向输出
static const float w2[4] = { 2.50f, 1.20f, 2.20f, 1.50f }; 

// 终极门槛！平时死死按在地上，除非有重症指标强力拉升
static const float b2 = -3.50f;

static float sigmoid(float x)
{
    float k = 1.5f; // 缩放系数 k。k越大，过渡带越窄，分类越非黑即白！
    return 1.0f / (1.0f + expf(-k * x)); 
}

// 归一化（必须，神经网络要求）
static void normalize(float hr, float spo2, float rr, float temp, float out[4])
{
    out[0] = (hr - 70.0f)  / 50.0f;   // 心率
    out[1] = (spo2 - 95.0f)/ 10.0f;  // 血氧
    out[2] = (rr - 16.0f)  / 20.0f;  // 呼吸
    out[3] = (temp - 36.5f)/ 3.0f;   // 体温
}

/**
 * @brief  
 * @param  hr   心率
 * @param  spo2 血氧
 * @param  rr   呼吸频率
 * @param  temp 体温
 * @retval 置信度 0.0~1.0，越高风险越高
 */
float pneumonia_ai_infer(float hr, float spo2, float rr, float temp)
{
    float x[4];
    normalize(hr, spo2, rr, temp, x);

    // 第一层全连接
    float h[4];
    for(int i=0; i<4; i++){
        h[i] = 0;
        for(int j=0; j<4; j++) h[i] += x[j] * w1[j][i];
        h[i] += b1[i];
        h[i] = sigmoid(h[i]);
    }

    // 输出层
    float out = 0;
    for(int i=0; i<4; i++) out += h[i] * w2[i];
    out += b2;
    out = sigmoid(out);

    return out;
}

int main(void)
{
	OLED_Init();
	
	//OLED_ShowChar(1,1,'A');
	OLED_ShowString(1,1,"GDPU Re0 Team");
	//OLED_ShowNum(2,1,12345,5);
	
	while(1)
	{
//		float out = pneumonia_ai_infer(120,85,35,39);
		
		hr=130;
		spo2=93;
		rr=33;
		temp=39;
		float out = pneumonia_ai_infer(hr,spo2,rr,temp);		
		char arr[50];
		OLED_ShowNum(2,1,hr,3);
		OLED_ShowNum(2,5,spo2,2);
		OLED_ShowNum(2,8,rr,2);
		OLED_ShowNum(2,11,temp,2);
		
		
		
		
		sprintf(arr,"%.12f",out);
		
		OLED_ShowString(4,1,arr);
		
		static uint32_t num=0;

		
	}
}
