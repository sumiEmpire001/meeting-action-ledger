#pragma once
#include <cstddef>
#include <string>
#include <vector>
namespace actions {
struct Proposal { std::size_t line; std::string owner; std::string action; std::string evidence; };
inline bool valid_owner(const std::string& s) {
 if(s.empty() || s.size()>80) return false;
 for(std::size_t i=0;i<s.size();++i) if(s[i]=='['||s[i]==']'||s[i]=='\n'||s[i]=='\r') return false;
 return true;
}
inline std::vector<Proposal> parse(const std::string& source) {
 if(source.size()>1024*1024) throw "source exceeds 1 MiB";
 std::vector<Proposal> out; std::size_t pos=0,line=1;
 while(pos<source.size()) {
   std::size_t end=source.find('\n',pos); if(end==std::string::npos) end=source.size();
   std::string raw=source.substr(pos,end-pos); if(!raw.empty() && raw[raw.size()-1]=='\r') raw.erase(raw.size()-1);
   const std::string prefix="ACTION ["; const std::string marker="]: ";
   if(raw.compare(0,prefix.size(),prefix)==0) {
     std::size_t close=raw.find(marker,prefix.size());
     if(close!=std::string::npos) {
       std::string owner=raw.substr(prefix.size(),close-prefix.size());
       std::string action=raw.substr(close+marker.size());
       if(valid_owner(owner) && !action.empty() && action.size()<=500)
         out.push_back(Proposal{line,owner,action,raw});
     }
   }
   pos=end+1; ++line;
 }
 return out;
}
}
