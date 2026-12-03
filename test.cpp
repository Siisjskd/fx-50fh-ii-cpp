#include "main.cpp"
#include <iostream>
int main() {
  struct Case { const wchar_t* text; double expected; } cases[] = {
    {L"2+3*4",14}, {L"(2+3)*4",20}, {L"2^3^2",512},
    {L"sin(30)",0.5}, {L"sqrt(81)",9}, {L"log(100)",2},
    {L"-2^2",-4}, {L"2(3+4)",14}, {L"2sin(30)",1}, {L"2^-2",0.25}
  };
  for (const auto& c : cases) {
    std::wstring text=c.text;
    if (std::abs(Parser{text,0,true}.evaluate()-c.expected)>1e-9) return 1;
  }
  try { std::wstring text=L"1/0"; Parser{text,0,true}.evaluate(); return 1; }
  catch (const std::exception&) {}
  input=L"sqrt(80353296"; press(L"EXE");
  if (result==L"Error" || std::abs(answer-std::sqrt(80353296.0))>1e-8) return 1;
  if(displayInput(L"sqrt(81")!=L"\u221a(81") return 1;
  press(L"AC"); press(L"SQRT"); press(L"DEL"); if(!input.empty())return 1;
  press(L"5"); press(L"SHIFT"); press(L"*"); press(L"2"); press(L"EXE"); if(answer!=20)return 1;
  press(L"AC"); press(L"5"); press(L"SHIFT"); press(L"/"); press(L"2"); press(L"EXE"); if(answer!=10)return 1;
  input=L"asin(0.5"; press(L"EXE"); if(std::abs(answer-30)>1e-8) return 1;
  press(L"AC"); press(L"2"); press(L"("); press(L"3"); press(L"+"); press(L"4"); press(L"EXE"); if(answer!=14) return 1;
  if(format(1e-20)==L"0") return 1;
  if(format(1.0/3.0)!=L"0.3333333333" || format(12.5)!=L"12.5" || format(42)!=L"42" || format(2.0/2.0)!=L"1") return 1;
  press(L"MODE"); press(L"4"); if(!statMode) return 1;
  press(L"1"); press(L"MPLUS"); press(L"3"); press(L"MPLUS");
  press(L"SHIFT"); press(L"2"); press(L"1"); press(L"EXE"); if(std::abs(answer-2)>1e-8) return 1;
  press(L"AC"); press(L"SHIFT"); press(L"2"); press(L"2"); press(L"EXE"); if(std::abs(answer-1)>1e-8) return 1;
  press(L"MODE"); press(L"1"); if(statMode) return 1;
  press(L"SHIFT"); press(L"MODE"); press(L"2"); if(degree) return 1;
  press(L"AC"); press(L"7"); press(L"SHIFT"); press(L"RCL"); press(L"MPLUS");
  press(L"AC"); press(L"RCL"); press(L"MPLUS"); press(L"EXE"); if(answer!=7) return 1;
  press(L"AC"); press(L"2"); press(L"EXP"); press(L"3"); press(L"EXE"); if(answer!=2000) return 1;
  press(L"AC"); press(L"5"); press(L"SHIFT"); press(L"RCL"); press(L"NEG");
  press(L"AC"); press(L"ALPHA"); press(L"NEG"); press(L"+"); press(L"2"); press(L"EXE"); if(answer!=7) return 1;
  press(L"AC"); press(L"2"); press(L"+"); press(L"4"); press(L"RECIP"); press(L"EXE"); if(std::abs(answer-2.25)>1e-8) return 1;
  press(L"AC"); press(L"5"); press(L"SHIFT"); press(L"RECIP"); press(L"EXE"); if(answer!=120) return 1;
  press(L"AC"); press(L"HYP"); press(L"SIN"); press(L"0"); press(L"EXE"); if(answer!=0) return 1;
  press(L"AC"); press(L"SHIFT"); press(L"7"); press(L"1"); press(L"EXE"); if(std::abs(answer-1.672621777e-27)>1e-37) return 1;
  press(L"MODE"); press(L"3"); if(!baseMode) return 1;
  press(L"POW"); press(L"TAN"); press(L"TAN"); press(L"EXE"); if(answer!=255 || result!=L"FF") return 1;
  press(L"SQR"); if(result!=L"255") return 1;
  press(L"AC"); press(L"LOG"); press(L"1"); press(L"0"); press(L"1"); press(L"EXE"); if(answer!=5) return 1;
  press(L"AC"); press(L"1"); press(L"1"); press(L"0"); press(L"RECIP"); press(L"1"); press(L"1"); press(L"0"); press(L"1"); press(L"EXE"); if(answer!=4 || result!=L"100") return 1;
  press(L"AC"); press(L"RECIP"); press(L"RIGHT"); press(L"2"); press(L"0"); press(L"EXE"); if(answer!=-1 || result!=L"1111111111") return 1;
  press(L"MODE"); press(L"1"); if(baseMode) return 1;
  press(L"MODE"); press(L"2"); if(!complexMode) return 1;
  press(L"1"); press(L"+"); press(L"2"); press(L"ENG"); press(L"EXE"); if(std::abs(complexAnswer.real()-1)>1e-9 || std::abs(complexAnswer.imag()-2)>1e-9) return 1;
  press(L"SHIFT"); press(L"EXE"); if(!showImag || result!=L"2")return 1;
  press(L"AC"); press(L"SQRT"); press(L"NEG"); press(L"4"); press(L"EXE"); if(std::abs(complexAnswer.imag()-2)>1e-9) return 1;
  press(L"MODE"); press(L"1"); press(L"FMLA"); press(L"0"); press(L"1"); press(L"EXE");
  press(L"1"); press(L"EXE"); press(L"NEG"); press(L"3"); press(L"EXE"); press(L"2"); press(L"EXE");
  if(formulaStage!=3 || std::abs(formulaResult.first-2)>1e-9 || std::abs(formulaResult.second-1)>1e-9)return 1;
  press(L"DOWN"); if(!formulaSecond)return 1; press(L"AC");
  for(int id=1;id<=23;++id){std::vector<double> values(wcslen(formulaSpecs[id-1].vars),1.0);if(id==1){values={1,-3,2};} if(id==3){values={3,4,5};} if(id==17){values={2,4,1,2};} if(!std::isfinite(calculateFormula(id,values,true).first))return 1;}
  press(L"MODE"); press(L"5"); if(menu!=Menu::RegType || !regMode)return 1; press(L"1");
  press(L"1"); press(L","); press(L"3"); press(L"MPLUS");
  press(L"2"); press(L","); press(L"5"); press(L"MPLUS");
  press(L"3"); press(L","); press(L"7"); press(L"MPLUS"); if(pairs.size()!=3)return 1;
  press(L"SHIFT"); press(L"2"); press(L"1"); press(L"RIGHT"); press(L"RIGHT"); press(L"1"); press(L"EXE"); if(std::abs(answer-1)>1e-9)return 1;
  press(L"AC"); press(L"SHIFT"); press(L"2"); press(L"1"); press(L"RIGHT"); press(L"RIGHT"); press(L"2"); press(L"EXE"); if(std::abs(answer-2)>1e-9)return 1;
  press(L"AC"); press(L"SHIFT"); press(L"1"); press(L"RIGHT"); press(L"3"); press(L"EXE"); if(std::abs(answer-34)>1e-9)return 1;
  auto single=linearRegression({{2,7}});if(single.meanX!=2 || single.meanY!=7 || !std::isnan(single.sampleX))return 1;
  auto flat=linearRegression({{1,3},{2,3}});if(flat.a!=3 || flat.b!=0 || !std::isnan(flat.r))return 1;
  press(L"AC");press(L"3");press(L",");press(L"7");press(L"SHIFT");press(L"MPLUS");if(pairs.size()!=2)return 1;
  press(L"MODE");press(L"1");press(L"1");press(L"2");press(L"+");press(L"3");press(L"EXE");if(answer!=15)return 1;
  press(L"LEFT");if(showingResult||inputCursor!=input.size())return 1;press(L"DEL");press(L"4");press(L"EXE");if(answer!=16)return 1;
  press(L"UP");if(input!=L"12+3" || result!=L"15")return 1;press(L"DOWN");if(input!=L"12+4" || result!=L"16")return 1;
  press(L"AC");press(L"UP");if(input!=L"12+4")return 1;press(L"DOWN");if(!input.empty())return 1;
  press(L"SQRT");press(L"9");press(L"LEFT");press(L"DEL");if(input!=L"9"||inputCursor!=0)return 1;
  press(L"AC");press(L"1");press(L"2");press(L"3");press(L"LEFT");press(L"LEFT");press(L"+");if(input!=L"1+23")return 1;press(L"EXE");if(answer!=24)return 1;
  press(L"+");press(L"2");press(L"EXE");if(answer!=26)return 1;press(L"7");if(input!=L"7")return 1;
  press(L"MODE");press(L"2");press(L"1");press(L"+");press(L"2");press(L"ENG");press(L"EXE");
  press(L"3");press(L"+");press(L"4");press(L"ENG");press(L"EXE");press(L"UP");press(L"SHIFT");press(L"EXE");if(result!=L"2")return 1;press(L"DOWN");if(displayedComplex!=std::complex<double>(3,4))return 1;
  press(L"MODE");press(L"1");
  // The issue's whole-number fractions must not produce a zero fraction.
  press(L"1");press(L"ABC");press(L"2");press(L"+");press(L"1");press(L"ABC");press(L"2");press(L"EXE");if(result!=L"1"||answer!=1)return 1;
  press(L"AC");press(L"2");press(L"ABC");press(L"3");press(L"*");press(L"3");press(L"EXE");if(result!=L"2"||answer!=2)return 1;
  // Exact result is 8888888/9449772114007: it cannot fit in ten cells.
  press(L"AC");for(auto k:{L"1",L"ABC",L"1",L"2",L"3",L"4",L"5",L"6",L"7",L"+",L"1",L"ABC",L"7",L"6",L"5",L"4",L"3",L"2",L"1",L"EXE"})press(k);
  if(result!=L"9.406457524e-07"||std::abs(answer-9.4064575238e-7)>1e-17)return 1;
  press(L"AC");for(auto k:{L"1",L"ABC",L"2",L"+",L"1",L"ABC",L"4",L"EXE"})press(k);if(result!=L"3\u23104"||answer!=0.75)return 1;
  press(L"ABC");if(result!=L"0.75")return 1;press(L"ABC");if(result!=L"3\u23104")return 1;
  press(L"AC");for(auto k:{L"0",L".",L"5",L"EXE",L"ABC"})press(k);if(result!=L"1\u23102")return 1;
  press(L"AC");for(auto k:{L"1",L"/",L"2",L"EXE",L"ABC"})press(k);if(result!=L"1\u23102")return 1;
  press(L"AC");for(auto k:{L"9",L"/",L"3",L"EXE"})press(k);if(result!=L"3")return 1;
  press(L"AC");for(auto k:{L"SQRT",L"0",L".",L"2",L"5",L"EXE",L"ABC"})press(k);if(result!=L"1\u23102")return 1;
  press(L"AC");for(auto k:{L"0",L".",L"7",L"5",L"EXE",L"ANS",L"EXE",L"ABC"})press(k);if(result!=L"3\u23104")return 1;
  press(L"AC");for(auto k:{L"1",L"ABC",L"1",L"ABC",L"2",L"EXE"})press(k);if(result!=L"1\u23101\u23102")return 1;
  press(L"SHIFT");press(L"ABC");if(result!=L"3\u23102")return 1;
  press(L"AC");for(auto k:{L"1",L"ABC",L"0",L"EXE"})press(k);if(result!=L"Error")return 1;
  press(L"AC");memory=0;for(auto k:{L"3",L"EXE",L"4",L"MPLUS"})press(k);if(answer!=4||memory!=4)return 1;
  press(L"ANS");press(L"EXE");if(answer!=4||result!=L"4")return 1;
  press(L"AC");press(L"6");press(L"SHIFT");press(L"MPLUS");if(answer!=6||memory!=-2)return 1;
  press(L"AC");for(auto k:{L"1",L"EXP",L"NEG",L"9",L"9",L"/",L"1",L"0",L"EXE"})press(k);if(answer!=0||result!=L"0")return 1;
  press(L"AC");for(auto k:{L"1",L"EXP",L"NEG",L"9",L"9",L"EXE"})press(k);if(answer!=1e-99)return 1;
  press(L"AC");for(auto k:{L"1",L"EXP",L"1",L"0",L"0",L"EXE"})press(k);if(result!=L"Error")return 1;
  {std::wstring s=L"1e-99/10*10";if(Parser{s,0,true}.evaluate()!=0)return 1;}
  {std::wstring s=L"1e-99/10";if(ComplexParser{s,0}.evaluate()!=std::complex<double>(0,0))return 1;}
  try { completedExpression(L"1)"); return 1; } catch (const std::exception&) {}
  std::cout << "Core checks passed\n";
}
