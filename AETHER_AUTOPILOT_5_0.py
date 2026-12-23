#!/usr/bin/env python3
"""AETHER AUTOPILOT 5.0 - guarded end-to-end PS2 project executor using local Ollama.

Safety model: six read-only specialist analyses -> master plan -> unified diff proposal ->
strict patch validation -> Git checkpoint -> apply -> fixed, locally detected build/test
commands -> bounded repair loop -> final report. Never executes model-provided shell commands.
"""
from __future__ import annotations
import argparse, datetime, json, os, pathlib, re, subprocess, sys, time, urllib.request, urllib.error

HERE = pathlib.Path(__file__).resolve().parent
ROOT = pathlib.Path(os.environ.get('AETHER_PROJECT_ROOT', HERE)).resolve()
CONFIG = ROOT / 'AETHER_OLLAMA_CONNECTION.env'
RUNS = ROOT / 'aether_agents' / 'runs'
EXCLUDED = {'.git','build','node_modules','__pycache__','.venv','venv','runs','data','logs','log','reports','artifacts','output','outputs','results','cache','tmp','third_party','vendor','datasets','testdata','fixtures'}
SUFFIXES = {'.c','.h','.cpp','.hpp','.cc','.hh','.py','.s','.asm','.cmake','.yml','.yaml'}
WORKERS = {
 'ENGINE':'Inspect PS2 engine architecture, memory, runtime, toolchain, build configuration and hardware compatibility.',
 'GAMEPLAY':'Inspect player, controls, combat, movement, camera, missions, progression and gameplay loops.',
 'GRAPHICS':'Inspect GS rendering, framebuffer, DMA, models, animation, textures, camera and performance.',
 'WORLD':'Inspect levels, environment, buildings, destruction, vehicles, NPCs, regions and content integration.',
 'SYSTEMS':'Inspect save/load, memory-card I/O, skills, economy, inventory, UI, audio and state persistence.',
 'QA':'Inspect integration, error paths, edge cases, tests, build reproducibility and regression risks.'}

def load_config():
    if not CONFIG.is_file(): raise RuntimeError(f'Missing Ollama config: {CONFIG}')
    d={}
    for line in CONFIG.read_text(encoding='utf-8',errors='replace').splitlines():
        s=line.strip()
        if s and not s.startswith('#') and '=' in s:
            k,v=s.split('=',1); d[k.strip()]=v.strip().strip('"\'')
    base=d.get('AETHER_OLLAMA_BASE_URL','').rstrip('/'); model=d.get('AETHER_OLLAMA_MODEL','')
    if not base or not model: raise RuntimeError('Ollama URL/model missing in AETHER_OLLAMA_CONNECTION.env')
    return base,model

def api(base, path, payload=None, timeout=900):
    data=json.dumps(payload).encode() if payload is not None else None
    req=urllib.request.Request(base+path,data=data,headers={'Content-Type':'application/json'} if data else {},method='POST' if data else 'GET')
    try:
        with urllib.request.urlopen(req,timeout=timeout) as r: return json.loads(r.read().decode())
    except urllib.error.HTTPError as e: raise RuntimeError(f'Ollama HTTP {e.code}: {e.read().decode(errors="replace")[:1500]}')

def generate(base,model,prompt,timeout,tokens):
    req=urllib.request.Request(base+'/api/generate',data=json.dumps({'model':model,'prompt':prompt,'stream':True,'keep_alive':'10m','options':{'temperature':0.15,'num_ctx':8192,'num_predict':tokens}}).encode(),headers={'Content-Type':'application/json'},method='POST')
    out=[]; last=time.monotonic(); start=last
    print('[OLLAMA] generating...',flush=True)
    with urllib.request.urlopen(req,timeout=timeout) as r:
        for raw in r:
            if not raw.strip(): continue
            item=json.loads(raw.decode()); piece=item.get('response','')
            if piece: out.append(piece); print(piece,end='',flush=True); last=time.monotonic()
            if item.get('error'): raise RuntimeError(item['error'])
            if item.get('done'): break
    print(f'\n[OLLAMA DONE {time.monotonic()-start:.1f}s]',flush=True)
    result=''.join(out).strip()
    if not result: raise RuntimeError('Ollama returned empty output')
    return result

def source_files():
    found=[]
    for p in ROOT.rglob('*'):
        if p.is_file() and p.suffix.lower() in SUFFIXES:
            try: rel=p.relative_to(ROOT)
            except ValueError: continue
            if not any(x.lower() in EXCLUDED for x in rel.parts): found.append(p)
    return sorted(found,key=lambda p:(0 if p.suffix.lower() in {'.c','.h','.cpp','.hpp'} else 1,len(str(p)),str(p).lower()))

def context(files, limit):
    blocks=[]; used=0
    for p in files:
        try: lines=p.read_text(encoding='utf-8',errors='replace').splitlines()
        except Exception: continue
        block='\n===== FILE '+p.relative_to(ROOT).as_posix()+' =====\n'+'\n'.join(f'{i:5}: {line}' for i,line in enumerate(lines,1))+'\n'
        if used+len(block)>limit:
            remaining=limit-used
            if remaining>1200:
                block=block[:remaining]+'\n[TRUNCATED: remaining source omitted]\n'; blocks.append(block)
            break
        blocks.append(block); used+=len(block)
    return ''.join(blocks)

def run(cmd, timeout=1800):
    print('\n[COMMAND]',subprocess.list2cmdline(cmd),flush=True)
    p=subprocess.run(cmd,cwd=ROOT,text=True,stdout=subprocess.PIPE,stderr=subprocess.STDOUT,timeout=timeout,shell=False)
    out=p.stdout or ''; print(out[-12000:],flush=True)
    return p.returncode,out

def detect_build_and_tests():
    if (ROOT/'Makefile').is_file(): build=[['make','-j2']]
    elif (ROOT/'makefile').is_file(): build=[['make','-j2']]
    elif (ROOT/'CMakeLists.txt').is_file(): build=[['cmake','-S','.','-B','build'],['cmake','--build','build','-j2']]
    elif (ROOT/'build.bat').is_file(): build=[['cmd','/c','build.bat']]
    elif (ROOT/'build.ps1').is_file(): build=[['powershell','-NoProfile','-ExecutionPolicy','Bypass','-File','build.ps1']]
    else: build=[]
    tests=[]
    if (ROOT/'CTestTestfile.cmake').exists() or (ROOT/'build'/'CTestTestfile.cmake').exists(): tests=[['ctest','--test-dir','build','--output-on-failure']]
    elif (ROOT/'tests').is_dir() and any((ROOT/'tests').glob('test_*.py')): tests=[[sys.executable,'-m','pytest','-q']]
    return build,tests

def git(*args): return subprocess.run(['git',*args],cwd=ROOT,text=True,stdout=subprocess.PIPE,stderr=subprocess.STDOUT)

def extract_patch(text):
    m=re.search(r'```diff\s*\n(.*?)\n```',text,re.S|re.I)
    if m: return m.group(1).strip()+'\n'
    m=re.search(r'(?:BEGIN_PATCH\s*\n)(.*?)(?:\nEND_PATCH)',text,re.S)
    return (m.group(1).strip()+'\n') if m else ''

def save(path,text):
    path.parent.mkdir(parents=True,exist_ok=True); path.write_text(text,encoding='utf-8')

def main():
    ap=argparse.ArgumentParser(description='AETHER 5.0 end-to-end guarded project executor')
    ap.add_argument('--task',default='Complete the AETHER PS2 game project: audit all source, implement the highest-priority real defects/features, build, test, repair, and report honestly.')
    ap.add_argument('--execute',action='store_true',help='Allow validated patch application. Without this flag, only audit and generate patch proposal.')
    ap.add_argument('--max-repairs',type=int,default=2)
    ap.add_argument('--timeout',type=int,default=900)
    ap.add_argument('--context-chars',type=int,default=36000)
    ap.add_argument('--worker-tokens',type=int,default=500)
    ap.add_argument('--master-tokens',type=int,default=1400)
    a=ap.parse_args()
    if not ROOT.is_dir(): raise RuntimeError(f'Project root not found: {ROOT}')
    base,model=load_config(); tags=api(base,'/api/tags',timeout=20); names=[x.get('name','') for x in tags.get('models',[])]
    if model not in names and not any(n.split(':')[0]==model.split(':')[0] for n in names): raise RuntimeError(f'Model {model} not installed. Available: {names}')
    files=source_files(); print(f'PROJECT: {ROOT}\nMODEL: {model}\nSOURCE FILES: {len(files)}',flush=True)
    if not files: raise RuntimeError('No eligible source/build files found.')
    stamp=datetime.datetime.now().strftime('%Y%m%d_%H%M%S'); RUNS.mkdir(parents=True,exist_ok=True)
    report=RUNS/f'AETHER_AUTOPILOT_{stamp}.md'; audit=[]; failures=[]
    # Each specialist receives a scoped inventory and a compact but real source excerpt.
    for name,role in WORKERS.items():
        ranked=sorted(files,key=lambda p:(-sum(1 for token in name.lower().split() if token in str(p).lower()),len(str(p))))
        scoped=ranked[:min(10,len(ranked))]; ctx=context(scoped,max(5000,a.context_chars//6))
        prompt=f'''You are AETHER {name} specialist. READ-ONLY audit; no edits or commands.\nTASK: {a.task}\nROLE: {role}\nPROJECT ROOT: {ROOT}\nSOURCE EXCERPTS (line numbers are exact):\n{ctx}\nRULES: report only observed facts supported by exact paths and line ranges. Label OBSERVED FACT / POTENTIAL ISSUE / UNVERIFIED. Never invent files, APIs, test results, builds or features. Keep recommendations actionable and PS2-compatible. Return prioritized findings, exact evidence [EVIDENCE: path:Lx-Ly], proposed implementation, tests and unknowns.'''
        print(f'\n===== SPECIALIST {name} =====',flush=True)
        try: body=generate(base,model,prompt,a.timeout,a.worker_tokens); audit.append((name,body))
        except Exception as e: failures.append(f'{name}: {type(e).__name__}: {e}'); print('[WORKER FAILED]',failures[-1],flush=True)
        save(report,'# AETHER AUTOPILOT 5.0\n\n'+f'Project: {ROOT}\nModel: {model}\n\n'+'\n\n'.join(f'## {n}\n{b}' for n,b in audit)+'\n\n## Failures\n'+'\n'.join(failures))
    if not audit: raise RuntimeError('All specialist workers failed; no changes made.')
    all_reports='\n\n'.join(f'### {n}\n{b}' for n,b in audit)
    fullctx=context(files,a.context_chars)
    plan_prompt=f'''You are AETHER MASTER. Integrate six specialist reports against the actual source excerpts. TASK: {a.task}\nREPORTS:\n{all_reports}\n\nSOURCE:\n{fullctx}\n\nProduce: (1) ranked verified findings, (2) dependency-ordered implementation plan, (3) acceptance tests, (4) exact file list. Clearly separate facts and hypotheses. Do not claim anything has been changed/tested. Then propose ONE minimal unified diff for the single highest-value safe implementation batch. Output the patch only inside one ```diff fenced block. Patch must be applicable from project root, use exact existing context, contain no absolute paths, no binary files, no generated files, and no changes to unrelated files. If no safe patch is justified, output NO_SAFE_PATCH.'''
    print('\n===== AETHER MASTER PLAN + PATCH =====',flush=True)
    master=generate(base,model,plan_prompt,a.timeout,a.master_tokens); patch=extract_patch(master)
    patch_path=RUNS/f'AETHER_PROPOSED_{stamp}.patch'; plan_path=RUNS/f'AETHER_PLAN_{stamp}.md'
    save(plan_path,master); save(patch_path,patch if patch else 'NO_SAFE_PATCH\n')
    print(f'\n[PLAN] {plan_path}\n[PATCH] {patch_path}',flush=True)
    status=git('rev-parse','--is-inside-work-tree')
    git_ok=status.returncode==0
    applied=False; build_log=[]; test_log=[]; repair_count=0; block=''
    if not a.execute: block='Proposal-only mode: rerun with --execute to permit validated changes.'
    elif not patch: block='Master did not produce a patch; no source changes made.'
    elif not git_ok: block='Project is not a Git worktree; refusing automatic edits without a recoverable Git checkpoint.'
    else:
        st=git('status','--porcelain')
        if st.stdout.strip(): block='Git working tree is not clean; preserving existing user modifications and refusing to apply patch.'
        else:
            branch=f'aether-autopilot-{stamp}'
            r=git('switch','-c',branch)
            if r.returncode: block='Could not create safety branch: '+r.stdout[-1500:]
            else:
                tmp=RUNS/f'AETHER_{stamp}.patch'; save(tmp,patch)
                chk=git('apply','--check',str(tmp))
                if chk.returncode: block='Patch validation failed; no changes applied: '+chk.stdout[-3000:]
                else:
                    aply=git('apply',str(tmp))
                    if aply.returncode: block='Patch application failed: '+aply.stdout[-3000:]
                    else: applied=True; print('[PATCH APPLIED] safety branch:',branch,flush=True)
    if applied:
        build_cmds,tests=detect_build_and_tests()
        if not build_cmds: block='Patch applied, but no recognized build entrypoint was found.'
        else:
            for attempt in range(a.max_repairs+1):
                build_ok=True; combined=''
                for cmd in build_cmds:
                    rc,out=run(cmd); build_log.append((cmd,rc,out)); combined+=out
                    if rc: build_ok=False; break
                if build_ok:
                    for cmd in tests:
                        rc,out=run(cmd); test_log.append((cmd,rc,out)); combined+=out
                        if rc: build_ok=False; break
                if build_ok: break
                if attempt>=a.max_repairs: block='Build/test still failing after repair limit.'; break
                repair_count+=1
                repair_prompt=f'''Fix the actual build/test failure with the smallest valid unified diff. Do not invent. Project root {ROOT}. Failure output:\n{combined[-14000:]}\nCurrent source context:\n{context(files,a.context_chars)}\nReturn only one ```diff fenced patch, or NO_SAFE_PATCH. No shell commands.'''
                fix=generate(base,model,repair_prompt,a.timeout,a.master_tokens); fp=extract_patch(fix)
                if not fp: block='Repair model did not provide a patch.'; break
                tmp=RUNS/f'AETHER_REPAIR_{stamp}_{repair_count}.patch'; save(tmp,fp)
                if git('apply','--check',str(tmp)).returncode: block='Repair patch failed git apply --check.'; break
                if git('apply',str(tmp)).returncode: block='Repair patch failed to apply.'; break
                applied=True
    final=['# AETHER AUTOPILOT 5.0 — FINAL REPORT',f'\nProject: `{ROOT}`',f'Model: `{model}`',f'Specialists completed: {len(audit)}/6',f'Worker failures: {len(failures)}',f'Patch generated: {bool(patch)}',f'Patch applied: {applied}',f'Repair iterations: {repair_count}',f'\nExecution status: {block or "Build/test completed successfully." if applied else "AUDIT AND PLAN GENERATED; no source edits applied."}', '\n## Master plan and patch proposal\n',master,'\n## Worker failures\n'+'\n'.join(failures)]
    for label,logs in [('Build',build_log),('Tests',test_log)]:
        final.append(f'\n## {label} logs\n')
        for cmd,rc,out in logs: final.append(f'Command: `{subprocess.list2cmdline(cmd)}`\nExit code: {rc}\n```text\n{out[-10000:]}\n```')
    save(report,'\n'.join(final)); print('\n========== AETHER AUTOPILOT FINISHED ==========',flush=True); print('REPORT:',report); print('PLAN:',plan_path); print('PATCH:',patch_path); print('PATCH APPLIED:',applied); print('BLOCKER:',block or 'none')
    return 0 if applied and not block else 2

if __name__=='__main__':
    try: raise SystemExit(main())
    except KeyboardInterrupt: print('\nInterrupted. Existing checkpoints retained.',file=sys.stderr); raise SystemExit(130)
    except Exception as e: print(f'FATAL: {type(e).__name__}: {e}',file=sys.stderr); raise SystemExit(1)
