#ifndef GAME_H
#define GAME_H

#include <string>
#include <iostream>
struct Node;
struct GameState;
class Card;
class Pile;

/**
 * Skill card type
 * MULTIPLIER: Increases the score multiplier for the next score card
 * HEAD_BUTT: Moves the card at the bottom (tail) of the discard pile to the top (head) of the draw pile
 */
enum SkillCardType {
    MULTIPLIER,
    HEAD_BUTT,
};

/** 
 * Card base class
 * TODO: Add member variables and functions if needed
 */
class Card {
public:
    explicit Card() = default;
    virtual ~Card() = default;
    // Execute card effect, implemented by derived classes. You need to implement the specific effect of the current card type in each derived class
    virtual void play(GameState& game_state) = 0;
};

/** 
 * Score card class
 * TODO: Add member variables and functions as needed
 * You can modify the destructor if needed
 */
class ScoreCard: public Card {
private:
    int _point;
public:
    explicit ScoreCard(int point);
    void play(GameState &game_state) override;
    ~ScoreCard() override = default;
};

/** 
 * Skill card class
 * TODO: Add member variables and functions as needed
 * You can modify the destructor if needed
 */
class SkillCard: public Card {
private:
    SkillCardType _skill_card_type;
public:
    explicit SkillCard(SkillCardType skill_card_type);
    void play(GameState &game_state) override;
    ~SkillCard() override = default;
};

/**
 * Power card class
 * TODO: Add member variables and functions as needed
 * You can modify the destructor if needed
 */
class PowerCard: public Card {
private:
    int _plus_count;
public:
    explicit PowerCard(int plus_count);
    void play(GameState &game_state) override;
    ~PowerCard() override = default;
};

/** 
 * Linked list node structure
 * TODO: Add or modify member variables and functions as needed
 */
struct Node {
    Card* card;
    Node *nex,*pre;
};

/** 
 * Pile class
 * All three piles (draw pile, discard pile, hand pile) are represented using this class
 * TODO: Modify as needed, add member variables and functions
 */
class Pile {
private:
    int size_;
public:
    Node* head;
    friend void outShuffle(GameState&);
    friend void inShuffle(GameState&);
    friend void oddEvenShuffle(GameState&);
    friend class GameController;

    // Constructor and destructor declarations
    // Please implement them in the later part of the file
    Pile();
    ~Pile();

    // Return pile size
    int size() const {
        return size_;
    }

    // Check if pile is empty
    bool empty() const {
        return size_ == 0;
    }

    // Add a card to the end of the pile
    // This function is used to initialize the pile in main.cpp
    // Please implement this function in the later part of the file
    void appendCard(Card* card);
    void add_head(Card* card);
    void remove_head();
    void remove_tail();
    void init();
    void del();
};

/**
 * Game state structure
 * Stores current game state information such as discard pile, draw pile, hand pile status, total score, current multiplier, etc.
 * TODO: Add member variables and functions as needed
 */
struct GameState {
    Pile hand_{};            // Hand pile
    Pile draw_pile_{};       // Draw pile
    Pile discard_pile_{};    // Discard pile
    int power_buff=0,multiplier=1;
    long long score=0;
    int shuffle_mode;
};

/** 
 * Shuffle function declarations
 * outShuffle: Shuffle the discard pile into the draw pile in order
 * inShuffle: Shuffle the discard pile into the draw pile in reverse order
 * oddEvenShuffle: Separate the discard pile by odd and even positions, with odd positions first and even positions last
 * Please implement these functions in the later part of this file
*/
void outShuffle(GameState &game_state);
void inShuffle(GameState &game_state);
void oddEvenShuffle(GameState &game_state);

/**
 * Game controller class
 * Used to handle game logic
 */
class GameController {
private:
    GameState game_state_;
    // Shuffle function pointer
    void (*shuffle_)(GameState&);
public:
    explicit GameController(int mode);

    // Draw 5 cards from the draw pile to the hand pile
    // This is a function declaration, please implement this function in the later part of the file
    void draw();

    // Play the card_to_play-th card in the hand pile (counting from 1)
    // This is a function declaration, please implement this function in the later part of the file
    void play(int card_to_play);

    // End the current turn, move all cards in the hand pile to the discard pile
    // This is a function declaration, please implement this function in the later part of the file
    void finish();

    // Shuffle in the specified manner
    // This is a function declaration, please implement this function in the later part of the file
    void shuffle();

    // Query current total score
    // This is a function declaration, please implement this function in the later part of the file
    int queryScore();

    // Query draw pile size
    int queryDrawPileSize() const {
        return game_state_.draw_pile_.size();
    }

    // Query hand pile size
    int queryHandSize() const {
        return game_state_.hand_.size();
    }

    // Query discard pile size
    int queryDiscardPileSize() const {
        return game_state_.discard_pile_.size();
    }

    // Get reference to the draw pile
    // Used to load cards in main.cpp
    Pile& drawPile() {
        return game_state_.draw_pile_;
    }
};

// ================= 洗牌函数实现 ===================

/**
 * Shuffle the discard pile into the draw pile in order
 * TODO: Implement this function
 */
void outShuffle(GameState& game_state) {
    Node ** nd=&game_state.discard_pile_.head;
    while ((*nd)->nex!=game_state.discard_pile_.head)
    {
        nd=&((*nd)->nex);
        game_state.draw_pile_.appendCard((*nd)->card);
    }
    game_state.discard_pile_.init();
}

/**
 * Shuffle the discard pile into the draw pile in reverse order
 * TODO: Implement this function
 */
void inShuffle(GameState& game_state) {
    Node ** nd=&game_state.discard_pile_.head;
    while ((*nd)->nex!=game_state.discard_pile_.head)
    {
        nd=&((*nd)->nex);
        game_state.draw_pile_.add_head((*nd)->card);
    }
    game_state.discard_pile_.init();
}

/**
 * Separate the discard pile by odd and even positions, with odd positions first and even positions last, and shuffle into the draw pile
 * TODO: Implement this function
 */
void oddEvenShuffle(GameState& game_state) {
    Node ** nd=&game_state.discard_pile_.head;
    int i=0;
    while ((*nd)->nex!=game_state.discard_pile_.head)
    {
        i++;nd=&((*nd)->nex);
        if (i&1)
        {game_state.draw_pile_.appendCard((*nd)->card);}
    }
    i=0;nd=&game_state.discard_pile_.head;
    while ((*nd)->nex!=game_state.discard_pile_.head)
    {
        i++;nd=&((*nd)->nex);
        if (!(i&1))
        {game_state.draw_pile_.appendCard((*nd)->card);}
    }
    game_state.discard_pile_.init();
}
    
// ======================================================




// ================== Game State Structure Implementation ===================
// If you added functions to the GameState structure, you can implement them here





// ======================================================




// ================= Card Class Implementation ===========================

// === Score Card Class Implementation ===
ScoreCard::ScoreCard(int point) {
    // TODO: Implement this constructor
    _point=point;
}

void ScoreCard::play(GameState &game_state) {
   // TODO: Implement score card effect
    game_state.score+=(_point+game_state.power_buff)*game_state.multiplier;
    game_state.multiplier=1;
    game_state.discard_pile_.appendCard(this);
}
// ===================

// === Skill Card Class Implementation ===
SkillCard::SkillCard(SkillCardType skill_card_type) {
    // TODO: Implement this constructor
    _skill_card_type=skill_card_type;
}
void SkillCard::play(GameState &game_state) {
    // TODO: Implement skill card effect
    if (_skill_card_type==MULTIPLIER)
    {
        game_state.multiplier++;
    }
    else if (_skill_card_type==HEAD_BUTT)
    {
        if (game_state.discard_pile_.size())
        {
            game_state.draw_pile_.add_head(game_state.discard_pile_.head->pre->card);
            game_state.discard_pile_.remove_tail();
        }
    }
    game_state.discard_pile_.appendCard(this);
}
// ===================

// === Power Card Class Implementation ===

// === Power Card Class Implementation ===
PowerCard::PowerCard(int plus_count) {
    // TODO: Implement this constructor
    _plus_count=plus_count;
}
void PowerCard::play(GameState &game_state) {
    // TODO: Implement power card effect
    game_state.power_buff+=_plus_count;
    delete this;
}
// ===================

// ======================================================




// ================= Pile Class Implementation ===========================
Pile::Pile() {
    // TODO: Implement this constructor
    size_=0;
    head=new Node;
    head->card=nullptr;head->nex=head->pre=head;
}
Pile::~Pile() {
    // TODO: Implement this destructor
    Node *cur=head->nex;
    while (cur!=head)
    {
       Node *nd=cur->nex;
        delete cur->card; delete cur;
       cur=nd;
    }
    delete head;
}

/**
  * Add a card to the end of the pile
  * TODO: Implement this function
  */
void Pile::appendCard(Card* card) {
    Node *nd=new Node;nd->card=card;
    nd->nex=head;nd->pre=head->pre;
    head->pre->nex=nd;head->pre=nd;
    size_++;
}
void Pile::add_head(Card* card) {
    Node *nd=new Node;nd->card=card;
    nd->nex=head->nex;nd->pre=head;
    head->nex->pre=nd;head->nex=nd;
    size_++;
}
void Pile::remove_head() {
    Node *nd=head->nex;
    head->nex=head->nex->nex;
    head->nex->pre=head;
    delete nd;
    size_--;
}
void Pile::remove_tail() {
    Node *nd=head->pre;
    head->pre=head->pre->pre;
    head->pre->nex=head;
    delete nd;
    size_--;
}
void Pile::init()
{
    Node *cur=head->nex;
    while (cur!=head)
    {
       Node *nd=cur->nex;
       delete cur;
       cur=nd;
    }
    delete head;
    size_=0;
    head=new Node;
    head->card=nullptr;head->nex=head->pre=head;
}
void Pile::del()
{
    size_--;
}

// TODO: Implement the functions you declared

// ======================================================




// ================= Game Controller Class Implementation ======================

/**
 * Constructor, initialize game state and shuffle mode
 * @param mode Shuffle mode, 1 for outShuffle, 2 for inShuffle, 3 for oddEvenShuffle
 * TODO: Implement this function
 */
GameController::GameController(int mode){
    game_state_.shuffle_mode=mode;
    shuffle();
}
/**
 * Draw 5 cards from the draw pile to the hand pile
 * TODO: Implement this function
 */
void GameController::draw() {
    Node **nd=&game_state_.draw_pile_.head;
    for (int i=1;i<=5;i++)
    { 
        if (!game_state_.draw_pile_.size())
        {
            if (game_state_.discard_pile_.size())
            {        
                shuffle();
            }
            else{break;}
        }
        game_state_.hand_.appendCard(game_state_.draw_pile_.head->nex->card);
        game_state_.draw_pile_.remove_head();
    }
}

/**
 * Play the card_to_play-th card in the hand pile (counting from 1)
 * TODO: Implement this function
 * Reference implementation approach:
    * 1. Find the corresponding hand card node
    * 2. Remove the card from the hand pile
    * 3. Execute the card's effect
    * 4. If it's a score card or skill card, move it to the discard pile; if it's a power card, delete it
 */
void GameController::play(int card_to_play) {
    Node **nd=&game_state_.hand_.head;
    for (int i=1;i<=card_to_play;i++)
    {
        nd=&(*nd)->nex;
    }
    (*nd)->card->play(game_state_);
    Node *nx=(*nd)->nex,*pr=(*nd)->pre;delete *nd;
    nx->pre=pr;pr->nex=nx;
    game_state_.hand_.del();
}

/**
 * Shuffle in the specified manner
 * TODO: Implement this function
 */
void GameController::shuffle() {
    if (game_state_.shuffle_mode==1){outShuffle(game_state_);}
    else if (game_state_.shuffle_mode==2){inShuffle(game_state_);}
    else if (game_state_.shuffle_mode==3){oddEvenShuffle(game_state_);}
}

/**
 * End the current turn, move all cards in the hand pile to the discard pile
 * TODO: Implement this function
 */
void GameController::finish() {
    while (game_state_.hand_.size())
    {
        game_state_.discard_pile_.appendCard(game_state_.hand_.head->nex->card);
        game_state_.hand_.remove_head();
    }
}

/**
 * Query current total score
 * TODO: Implement this function
 */
int GameController::queryScore() {
    return game_state_.score;
}

#endif //GAME_H
