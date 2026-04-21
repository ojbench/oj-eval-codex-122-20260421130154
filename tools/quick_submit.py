#!/usr/bin/env python3
import os, json, requests

def load_token():
    tok = os.environ.get('ACMOJ_TOKEN')
    if tok:
        return tok
    try:
        with open('.acmoj_token','r',encoding='utf-8') as f:
            t=f.read().strip()
            if t:
                return t
    except Exception:
        pass
    try:
        with open('.env','r',encoding='utf-8') as f:
            for line in f:
                line=line.strip()
                if line and not line.startswith('#') and line.startswith('ACMOJ_TOKEN='):
                    return line.split('=',1)[1]
    except Exception:
        pass
    return None

def main():
    token = load_token()
    if not token:
        print('Missing token')
        raise SystemExit(1)
    os.environ.setdefault('NO_PROXY','acm.sjtu.edu.cn')
    os.environ.setdefault('no_proxy','acm.sjtu.edu.cn')
    with open('src.hpp','r',encoding='utf-8') as f:
        code=f.read()
    url='https://acm.sjtu.edu.cn/OnlineJudge/api/v1/problem/2994/submit'
    headers={
        'Authorization': 'Bearer '+token,
        'Content-Type': 'application/x-www-form-urlencoded',
        'User-Agent': 'ACMOJ-Python-Client/2.2',
    }
    res = requests.post(url, headers=headers, data={'language':'cpp','code':code}, timeout=20, proxies={'https': None,'http': None})
    print(res.status_code)
    print(res.text)
    try:
        j=res.json()
        print('submission_id:', j.get('id'))
    except Exception:
        pass

if __name__=='__main__':
    main()

