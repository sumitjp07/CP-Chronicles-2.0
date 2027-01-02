/*
Time Complexity: O(2^k)
Space Complexity: O(k)
 At idx == k, if prod != 1, add sign * (n / prod) to ans, starting with dfs(0, 1, -1) so odd-sized subsets add and even-sized subsets subtract without overflow.
*/

import java.io.*;

public class Main
{
    static long n,ans=0;
    static int k;
    static long primes[];

    static void dfs(int idx,long prod,int sign)
    {
        if(idx==k)
        {
            if(prod!=1)
            {
                ans+=sign*(n/prod);
            }
            return;
        }
        dfs(idx+1,prod,sign);
        long p=primes[idx];
        if(prod<=n/p)
        {
            dfs(idx+1,prod*p,-sign);
        }
    }

    public static void main(String args[]) throws Exception
    {
        BufferedReader br=new BufferedReader(new InputStreamReader(System.in));
        StringTokenizer st=new StringTokenizer(br.readLine());
        n=Long.parseLong(st.nextToken());
        k=Integer.parseInt(st.nextToken());
        primes=new long[k];
        st=new StringTokenizer(br.readLine());
        for(int i=0;i<k;i++)
        {
            primes[i]=Long.parseLong(st.nextToken());
        }
        dfs(0,1,-1);
        System.out.println(ans);
    }
}
