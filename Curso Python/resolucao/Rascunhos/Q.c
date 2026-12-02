#include <stdio.h>

int main()
{
    int T;

    scanf("%d", &T);

    for(int i = 0; i < T; i++)
    {
        int N, K;
        
        scanf("%d %d", &N, &K);
        
        int vol[N], I[N];
        
        for(int j = 0; j < N; j++)
        {
            int H, W, L;

            scanf("%d%d%d%d", &I[j], &H, &W, &L);

            vol[j] = H * W * L;
        }

        int cont2 = 0, aux;

        for(int cont = 0; cont < N - 1; cont++)
        {
           cont2++;
           for(int j = cont2; j < N; j++)
            {
                if(vol[cont] <= vol[j])
                {
                    aux = I[cont];
                    I[cont] = I[j];
                    I[j] = aux;
                }
            }
        }

        for(int j = 0; j < K; j++)
        {
            printf("%d ", I[j]);
        }
    }
    return 0;
}
