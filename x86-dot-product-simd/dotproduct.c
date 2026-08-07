void dotProductC(float* A, float* B, int n, float* sdot)
{
    float sum = 0.0f;

    for (int i = 0; i < n; i++)
    {
        sum += A[i] * B[i];
    }

    *sdot = sum;
}