#!/usr/bin/env python3
import os, json, requests, sys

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
    if len(sys.argv) < 2:
        print('Usage: quick_status.py <submission_id>')
        raise SystemExit(1)
    token = load_token()
    if not token:
        print('Missing token')
        raise SystemExit(1)
    sid = int(sys.argv[1])
    os.environ.setdefault('NO_PROXY','acm.sjtu.edu.cn')
    os.environ.setdefault('no_proxy','acm.sjtu.edu.cn')
    url=f'https://acm.sjtu.edu.cn/OnlineJudge/api/v1/submission/{sid}'
    headers={'Authorization': 'Bearer '+token, 'User-Agent': 'ACMOJ-Python-Client/2.2'}
    r=requests.get(url, headers=headers, timeout=15, proxies={'https': None,'http': None})
    print(json.dumps(r.json() if r.content else {'status':'success'}))

if __name__=='__main__':
    main()

