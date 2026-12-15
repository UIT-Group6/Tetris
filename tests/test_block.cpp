// tests/test_block.cpp - kiem thu Block::rotate() (xoay khoi 90 do theo chieu kim dong ho).
// Chi dung ham public cua Block va Board.
// Chi bien dich duoc sau khi PR "xoay khoi" (feature/rotate-block) da duoc merge vao main.
//
// Bien dich va chay (o thu muc goc cua repo):
//   g++ -std=c++11 -Isrc tests/test_block.cpp src/Block.cpp src/Board.cpp -o test_block.exe
//   test_block.exe

#include "Block.h"
#include "Board.h"
#include <iostream>
#include <memory>
#include <string>
static int fails=0, checks=0;
#define CHECK(c,m) do{checks++; if(!(c)){fails++; std::cout<<"[FAIL] "<<m<<"\n";}}while(0)
static std::string dump(const Block& b){ std::string s; for(int i=0;i<4;i++){for(int j=0;j<4;j++)s+=b.cell(i,j); s+='|';} return s; }
static std::unique_ptr<Block> make(int k){
  switch(k){case 0:return std::unique_ptr<Block>(new IBlock);case 1:return std::unique_ptr<Block>(new OBlock);case 2:return std::unique_ptr<Block>(new TBlock);
  case 3:return std::unique_ptr<Block>(new SBlock);case 4:return std::unique_ptr<Block>(new ZBlock);case 5:return std::unique_ptr<Block>(new JBlock);default:return std::unique_ptr<Block>(new LBlock);} }
int main(){
  const char* names="IOTSZJL";
  for(int k=0;k<7;k++){
    auto b=make(k); std::string s0=dump(*b);
    int cnt0=0; for(int i=0;i<4;i++)for(int j=0;j<4;j++) if(b->filled(i,j)) cnt0++;
    for(int r=1;r<=4;r++){ b->rotate(); int cnt=0; for(int i=0;i<4;i++)for(int j=0;j<4;j++) if(b->filled(i,j)) cnt++;
      CHECK(cnt==cnt0, std::string(1,names[k])+": so o khong doi sau xoay"); }
    CHECK(dump(*b)==s0, std::string(1,names[k])+": xoay 4 lan ve hinh cu");
  }
  { OBlock o; std::string s=dump(o); o.rotate(); CHECK(dump(o)==s,"O khong doi khi xoay"); }
  { IBlock i; i.rotate(); CHECK(dump(i)=="  I |  I |  I |  I |","I ngang -> doc (cot 2)"); i.rotate(); CHECK(dump(i)=="    |    |IIII|    |","I xoay 180 -> ngang hang 2"); }
  { TBlock t; t.rotate(); CHECK(dump(t)==" T  | TT | T  |    |","T huong len -> xoay cw -> chia sang phai"); }
  // xoay theo chieu kim dong ho: L " L ","LLL" -> cw
  { LBlock l; l.rotate(); CHECK(dump(l)==" L  | L  | LL |    |","L xoay cw dung huong"); }
  // va cham: Board::canPlace sau khi xoay
  Board b;
  { TBlock t; t.rotate(); t.moveBy(0,1); CHECK(b.canPlace(t,0,0),"T o y=1: xoay duoc"); }
  { IBlock i; i.moveBy(-4,2); /* x=1, cot 1..4 */ CHECK(b.canPlace(i,0,0),"I ngang sat tuong trai hop le"); i.rotate(); CHECK(b.canPlace(i,0,0),"I doc o x=1 hop le"); i.moveBy(-2,0); CHECK(b.canPlace(i,0,0),"I doc cot 1 sat tuong"); i.rotate(); i.rotate(); i.rotate(); CHECK(!b.canPlace(i,0,0),"I ngang x=-1 nam ngoai tuong -> Game se hoan tac"); }
  std::cout<<(checks-fails)<<"/"<<checks<<" kiem tra dat"<<(fails?"  -> CO LOI\n":"  -> TAT CA DAT\n");
  return fails?1:0; }
