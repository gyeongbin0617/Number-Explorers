#include "scene_internal.h"
void guide_rules(App *a){
    const char *title=SAY(a,"숫자 탐험대","Number Explorers"),*example=SAY(a,"학습   →   게임","Learn   →   Play"),*one=SAY(a,"학습에서 연습하고 게임으로 놀아요.","Practice in Learning, then pick a game."),*two=SAY(a,"틀린 문제는 메인 오답노트에서 확인해요.","Open the notebook from the home screen to see mistakes.");
    switch(a->scene){
    case MATCH:case SETUP:case TUTORIAL:case RESULT:
        title=SAY(a,"369 하는 법","How to play 369");example="7   →   8   →   9   →   10";
        one=SAY(a,"3·6·9가 있으면 그 개수만큼 박수!  9는 한 번, 33은 두 번.","Clap once for each 3, 6 or 9. One clap for 9, two for 33.");
        two=a->chosen==ITEMS?SAY(a,"Q 방패 · W 시간 · E 넘기기. 이벤트의 새 규칙을 봐요.","Q shield / W extra time / E skip. Watch the event rules."):SAY(a,"스페이스는 숫자, C는 박수예요. 박수 뒤 잠깐 기다리면 제출돼요.","Space says the number. Press C to clap, then pause to submit.");break;
    case TRAIN:title=SAY(a,"숫자 기차 타는 법","How to ride the train");example="10   →   12   →   ?   →   16";
        one=SAY(a,"2씩 커져요. 이 기차의 빈칸은 14!","Each car adds 2. The missing number is 14!");
        two=SAY(a,"?를 왼쪽부터 채워요. 어려움에서는 변화 폭도 달라져요.","Fill blanks from the left. On hard, the steps can change.");break;
    case LEARN:case LEARN_SETUP:
        if(a->learn_kind==GAME_TABLES){title=SAY(a,"구구단을 외우자","Times Table Jam");example="3 × 4 = 12";one=SAY(a,"3개씩 4묶음이면 12예요.","Four groups of three make twelve.");two=SAY(a,"한 단의 9문제를 맞히면 한 판을 마쳐요.","Answer all nine facts to finish a round.");}
        else{title=SAY(a,"사칙연산 학습","Arithmetic practice");example="4 + 3 = 7";one=SAY(a,"더할 땐 원을 모으고, 뺄 땐 줄 친 원을 빼요.","Count both colors to add. Skip crossed circles to subtract.");two=SAY(a,"곱할 땐 모든 묶음을, 나눌 땐 한 묶음 안을 세요.","Multiply: count all groups. Divide: count one group.");}break;
    case COUNT_STUDY:case STUDY_HUB:title=SAY(a,"숫자 학습","Learning");example="8   →   9   →   10";
        one=SAY(a,"숫자 넘기기는 박수 없이 0부터 만까지 1씩 세어요.","Count from 0 to 10,000, one step at a time.");two=SAY(a,"사칙연산은 100 이하의 수로 연습해요. 시간 제한은 없어요.","Practice arithmetic using numbers up to 100. No timer.");break;
    case REVIEW:title=SAY(a,"모드별 오답노트","Your mistake notebook");example="3 × 4 = ?";one=SAY(a,"위에서 모드를 고르면 내가 틀린 문제만 나와요.","Choose a mode to see your mistakes in it.");two=SAY(a,"내 답을 확인하고 ‘이해했어요’를 누르면 목록에서 사라져요.","Compare answers. Choose “Got it” to hide that entry.");break;
    case INVENTORY:title=SAY(a,"내 인벤토리","Your inventory");example=SAY(a,"판수 해금   /   코인 구매","Play unlocks   /   Coin purchases");one=SAY(a,"친구들은 판수로 만나요. 팡이와 초롱이는 1,500코인으로 먼저 만날 수도 있어요.","Friends unlock by play. Panda and Froggy can also join early for 1,500 coins.");two=SAY(a,"새 배경은 하나에 3,000코인. 한 번 사면 계속 쓸 수 있어요.","A new background costs 3,000 coins. Once owned, equip it any time.");break;
    case HANOI_SETUP:case HANOI_GAME:
        title=SAY(a,"하노이탑 하는 법","How to play Hanoi");example=SAY(a,"출발 기둥  →  도착 기둥","Source rod  →  Destination rod");
        one=SAY(a,"맨 위 고리 하나씩 옮겨요. 작은 고리 위에 큰 고리는 놓을 수 없어요.","Move one top ring at a time. Never put a large ring on a smaller one.");
        two=SAY(a,"모두 맨 오른쪽에 쌓아요. 어려움은 최소 이동 횟수 안에 끝내야 해요.","Stack all rings on the last rod. Hard mode allows only the minimum moves.");break;
    default:break;
    }
    guide_frame(a,title);
    ui_round(a,263,237,754,90,24,LAVENDER);ui_text(a,example,640,258,33,PLUM,true);
    ui_text(a,one,640,369,22,PLUM,true);ui_text(a,two,640,428,20,MUTED,true);
}
