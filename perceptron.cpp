#include <iostream>

using namespace std;

int step(float x)
{
    if (x >= 0)
        return 1;
    else return 0;
}
int step_threshold(float x)
{
    return x >= 0.5 ? 1 : 0;
}
int main()
{
    int n = 2, iter = 4;
    float thres = 0.2;

    float weights[n] = {0.3, -0.1};

    int x[iter * n] = {0, 0, 0, 1, 1, 0, 1, 1};
    int y_des[iter] = {0, 0, 0, 1};
    int y[iter] = {};

    float alpha = 0.1;
    int error[iter];
    float delta_weight[n];
    int epochs = 5;

    for (int e =0; e < epochs; e++)
    {
        cout <<"epoch:"<<e <<endl;

        for (int p =0; p < iter; p++)
        {
            cout <<"initial weights:"<<flush;
            for (int i = 0; i < n; i++)
                cout << weights[i]<<" "<<flush;

            float sum =0.0;

            for (int i = 0; i < n; i++)
            {
                sum+= x[p * n + i] * weights[i];
            }
            y[p] = step(sum - thres);

            error[p] = y_des[p] - y[p];

            for (int i = 0; i < n; i++)
            {
                delta_weight[i] = alpha * x[p * n+ i] * error[p];

                weights[i] += delta_weight[i];

            }
            cout << ", desired output:"<< y_des[p] << ", calculated output:"<< y[p]<< ", error:"<< error[p]<<", final weights:"<<flush;
            for (int i =0; i < n; i++)
                cout <<weights[i]<<" ";
            cout <<endl;
        }
    }

    int x_new[iter *n] ={0, 0, 0, 1, 1, 0, 1, 1};
    int y_des_new[iter] = {0, 0, 0, 1};
    int y_new[iter];

    //prediction on new
    cout <<endl;
    for(int p =0; p <iter; p++)
    {
        float sum =0.0;
        for (int i=0; i <n; i++)
            sum += x_new[p * n +i] * weights[i];
        y_new[p] = step(sum - thres);

        cout << "desired output:"<<y_des_new[p] << ", calculated output:"<<y_new[p]<<endl;
    }

    return 0;
}
