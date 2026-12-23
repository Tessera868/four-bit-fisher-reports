"""Replay every shipped implementation in a clean temporary directory, compare every output line."""
import pathlib,sys,subprocess,shutil,tempfile,difflib
root=pathlib.Path(__file__).resolve().parent
cc=shutil.which('g++') or shutil.which('clang++')
if not cc:sys.exit('A C++17 compiler (g++ or clang++) is required; Python-only binary subset: python binary_reference.py')
with tempfile.TemporaryDirectory() as td:
 for name in ('fisher_tree','fisher_partitions','independent','binary_reference'):
  if name=='binary_reference':cmd=[sys.executable,str(root/(name+'.py'))]
  else:
   out=pathlib.Path(td)/name
   subprocess.run([cc,'-std=c++17','-O3',str(root/(name+'.cpp')),'-o',str(out)],check=True)
   cmd=[str(out)]
  text=subprocess.check_output(cmd,text=True)
  expected=(root/(name+'.log')).read_text()
  if text!=expected:sys.exit('mismatch in '+name+'\n'+''.join(difflib.unified_diff(expected.splitlines(keepends=True),text.splitlines(keepends=True))))
  print('PASS',name,flush=True)
print('ALL FOUR REPLAYS MATCH')
