/*
Time Complexity: O(n + log {MOD})
Space Complexity: O(n)

If n is odd, no valid bracket sequence exists, so the answer is 0. For even n = 2k, the count is the Catalan number C_k = (2k)! / (k! * (k + 1)!) modulo 10^9 + 7.
Precompute factorials and inverse factorials up to n in O(n) using modular exponentiation, then multiply fact[n] * invFact[k] * invFact[k + 1] mod 10^9 + 7.
*/

import java.io.*;

public class Main
{
    static final int MOD=1000000007;

    static class FastScanner
    {
        private final byte[] buffer=new byte[1<<16];
        private int ptr=0,len=0;
        private final InputStream in=System.in;

        private int readByte() throws IOException
        {
            if(ptr>=len)
            {
                len=in.read(buffer);
                ptr=0;
                if(len<=0)
                {
                    return -1;
                }
            }
            return buffer[ptr++];
        }

        int nextInt() throws IOException
        {
            int c=readByte();
            while(c<=' ')
            {
                if(c==-1)
                {
                    return -1;
                }
                c=readByte();
            }
            int sign=1;
            if(c=='-')
            {
                sign=-1;
                c=readByte();
            }
            int val=0;
            while(c>' ')
            {
                val=val*10+(c-'0');
                c=readByte();
            }
            return val*sign;
        }
    }

    static long modPow(long base,long exp)
    {
        long res=1;
        base%=MOD;
        while(exp>0)
        {
            if((exp&1L)!=0)
            {
                res=(res*base)%MOD;
            }
            base=(base*base)%MOD;
            exp>>=1;
        }
        return res;
    }

    public static void main(String args[]) throws Exception
    {
        FastScanner sc=new FastScanner();
        int n=sc.nextInt();

        if((n&1)!=0)
        {
            System.out.println(0);
            return;
        }

        int k=n>>1;
        long fact[]=new long[n+1];
        long invFact[]=new long[n+1];

        fact[0]=1;
        for(int i=1;i<=n;i++)
        {
            fact[i]=(fact[i-1]*i)%MOD;
        }

        invFact[n]=modPow(fact[n],MOD-2);
        for(int i=n;i>=1;i--)
        {
            invFact[i-1]=(invFact[i]*i)%MOD;
        }

        long ans=fact[n];
        ans=(ans*invFact[k])%MOD;
        ans=(ans*invFact[k+1])%MOD;

        System.out.println(ans);
    }
}
