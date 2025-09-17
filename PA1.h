#pragma once
#include <vector>
#include <string>
#include <random>
#include <ctime>
#include <stdexcept>
#include <algorithm>

class QuestionBank {

public:
    void resetASkedQuestions() {
        askedQuestions.clear();
    }

public:
    struct Question {
        std::string text;
        char correctAnswer;
    };

private:
    std::vector<int> askedQuestions;
    std::vector<Question> questions;


    bool hasBeenAsked(int index) {
        return std::find(askedQuestions.begin(), askedQuestions.end(), index) != askedQuestions.end();
    }

public:
    Question getRandomUniqueQuestion() {
        if (askedQuestions.size() >= questions.size()) {
            throw std::runtime_error("All questions have been asked.");
        }

        int index;
        do {
            index = std::rand() % questions.size();
        } while (hasBeenAsked(index));

        askedQuestions.push_back(index);
        return questions[index];
    }

    void addCommand(const std::string& text, char correct) {
        questions.push_back({text, (char)toupper(correct)});
    }

        bool removeCommand(const std::string& text) {
        auto it = std::remove_if(questions.begin(), questions.end(),
           [&](const Question& q) { return q.text == text; });

        if (it != questions.end()) {
            questions.erase(it, questions.end());
            return true;
        }
        return false;
    }

    void displayAll() const {
        std::cout << "\n=== All Commands ===\n";
        for (size_t i = 0; i < questions.size(); ++i) {
            std::cout << i + 1 << ". " << questions[i].text << " (Correct: " << questions[i].correctAnswer << ")\n";
        }
        std::cout << "====================\n";
    }

    void saveToCSV(const std::string& filename) const {
        std::ofstream file(filename);
        for (const auto& q : questions) {
            file << q.text << "," << q.correctAnswer << "\n";
        }
    }

    Question getRandomQuestion() {
        int index = std::rand() % questions.size();
        return questions[index];
    }

    struct PreWritten {
        std::string text;
        char correctAnswer;
    };

    QuestionBank() {
        
        PreWritten prewrittenQuestions[79] = {
            {"What is the largest planet in our solar system?\nA) Earth\nB) Mars\nC) Jupiter", 'C'},
            {"What is the best class at WSU?\nA) CPTS_223\nB) Math_171 \nC) Chem_104 ", 'A'},
            {"Who played Deadpool in the 2016 movie?\nA) Brad Pitt\nB) Ryan Reynolds\nC) Hugh Jackman ", 'B'},
            {"Where is the capital of the United States?\nA) New York City\nB) Washington D.C.\nC) Los Angeles", 'B'},
            {"What is the most popular video game of all time?\nA) Minecraft\nB) Fortnite\nC) Tetris", 'A'},
            {"In Stranger Things, what is the name of Eleven’s favorite snack?\nA) Twinkies\nB) Eggo Waffles\nC) Oreos", 'B'},
            {"Which Marvel movie first introduced Spider-Man into the MCU?\nA) Captain America: Civil War\nB) Avengers: Age of Ultron\nC) Spider-Man: Homecoming", 'A'},
            {"In The Office, what does Jim frequently put Dwight’s stapler in?\nA) Jell-O\nB) Cake\nC) Coffee Mug", 'A'},
            {"Who voices Donkey in Shrek?\nA) Eddie Murphy\nB) Chris Rock\nC) Kevin Hart", 'A'},
            {"In Harry Potter, what house is Draco Malfoy in?\nA) Gryffindor\nB) Ravenclaw\nC) Slytherin", 'C'},
            {"Which video game series features Master Chief?\nA) Call of Duty\nB) Halo\nC) Destiny", 'B'},
            {"What color is the Among Us crewmate most often suspected as 'sus'?\nA) Red\nB) Blue\nC) Green", 'A'},
            {"In Star Wars, who said 'I am your father'?\nA) Luke Skywalker\nB) Darth Vader\nC) Obi-Wan Kenobi", 'B'},
            {"Which Pokémon is known as #25 in the Pokédex?\nA) Pikachu\nB) Charmander\nC) Eevee", 'A'},
            {"What is the name of the song Rick Astley is famous for?\nA) Never Gonna Let You Down\nB) Never Gonna Give You Up\nC) Always On My Mind", 'B'},
            {"In Minecraft, what do you need to enter the Nether?\nA) Ender Pearls\nB) Obsidian and Flint & Steel\nC) Redstone and Diamond", 'B'},
            {"Which Avenger can lift Thor’s hammer in Endgame?\nA) Iron Man\nB) Captain America\nC) Hulk", 'B'},
            {"What is the name of the upside-down world in Stranger Things?\nA) The Shadow Realm\nB) The Nether\nC) The Upside Down", 'C'},
            {"In Breaking Bad, what is Walter White’s street name?\nA) Heisenberg\nB) Scarface\nC) Eisenhower", 'A'},
            {"Which Legend of Zelda game first introduced open-world exploration?\nA) Ocarina of Time\nB) Breath of the Wild\nC) Twilight Princess", 'B'},
            {"In Marvel, what metal is Captain America’s shield made from?\nA) Adamantium\nB) Vibranium\nC) Titanium", 'B'},
            {"Who is the main character in the God of War series?\nA) Ares\nB) Kratos\nC) Hades", 'B'},
            {"Which Netflix series made 'The Demogorgon' famous?\nA) The Witcher\nB) Stranger Things\nC) Dark", 'B'},
            {"In Pokémon, what does Pikachu evolve into?\nA) Raichu\nB) Jolteon\nC) Pichu", 'A'},
            {"What is the name of Tony Stark’s A.I. assistant before FRIDAY?\nA) JARVIS\nB) VISION\nC) ALFRED", 'A'},
            {"In Game of Thrones, who is known as the 'Mother of Dragons'?\nA) Cersei Lannister\nB) Arya Stark\nC) Daenerys Targaryen", 'C'},
            {"Which fast-food chain is famous for the slogan 'I’m Lovin’ It'?\nA) McDonald’s\nB) Burger King\nC) Wendy’s", 'A'},
            {"What game popularized the Battle Royale genre?\nA) Fortnite\nB) PUBG\nC) Apex Legends", 'B'},
            {"In Spider-Man: Into the Spider-Verse, what is the name of the main Spider-Man character?\nA) Peter Parker\nB) Miles Morales\nC) Gwen Stacy", 'B'},
            {"Which TV show features a baby version of yoda called Grogu?\nA) Obi-Wan Kenobi\nB) The Mandalorian\nC) Andor", 'B'},
            {"Which Arrowverse show started with Oliver Queen returning to Starling City after being stranded on an island?\nA) Arrow\nB) The Flash\nC) Supergirl", 'A'},
            {"Who is Barry Allen’s main nemesis in The Flash TV series?\nA) Reverse-Flash\nB) Gorilla Grodd\nC) The Writers", 'C'},
            {"Which Arrowverse hero is also known as the Scarlet Speedster?\nA) Superman\nB) The Flash\nC) Green Arrow", 'B'},
            {"Which Arrowverse show introduced the character Sara Lance as the White Canary?\nA) Arrow\nB) Legends of Tomorrow\nC) Batwoman", 'B'},
            {"Who is the Kryptonian cousin of Superman featured in the Arrowverse?\nA) Kara Danvers\nB) Lois Lane\nC) Diana Prince", 'A'},
            {"Which Arrowverse crossover event first brought all the shows together?\nA) Crisis on Infinite Earths\nB) Elseworlds\nC) Invasion!", 'C'},
            {"What is the real name of the hero Firestorm in the Arrowverse?\nA) Jefferson Pierce\nB) Ronnie Raymond\nC) Ray Palmer", 'B'},
            {"Which Arrowverse show features Ray Palmer as The Atom?\nA) Legends of Tomorrow\nB) Arrow\nC) Batwoman", 'A'},
            {"Who is the sister of Oliver Queen in Arrow?\nA) Felicity Smoak\nB) Thea Queen\nC) Dinah Drake", 'B'},
            {"Which Arrowverse character becomes the vigilante known as Spartan?\nA) John Diggle\nB) Cisco Ramon\nC) Mick Rory", 'A'},
            {"Which anime features Yuji Itadori consuming a cursed object known as Sukuna’s finger?\nA) Dragon Ball Z\nB) Jujutsu Kaisen\nC) Naruto", 'B'},
            {"In Jujutsu Kaisen, who is Yuji’s mentor at Jujutsu High?\nA) Saturo Gojo\nB) Megumi Fushiguro\nC) Kento Nanami", 'A'},
            {"Which cursed technique is used by Megumi Fushiguro?\nA) Ten Shadows\nB) Black Flash\nC) Domain Expansion", 'A'},
            {"What is the name of the powerful curse that resides within Yuji Itadori?\nA) Sukuna\nB) Mahito\nC) Jogo", 'A'},
            {"Who is the main antagonist in the first season of Jujutsu Kaisen?\nA) Mahito\nB) Sukuna\nC) Geto Suguru", 'A'},
            {"In Jujutsu Kaisen, who is the strongest? \nA) Saturo Gojo\nB) Sukuna\nC) Gege Akutami", 'A'},
            {"What is the name of the school where Jujutsu sorcerers train?\nA) Tokyo Jujutsu High\nB) Kyoto Jujutsu High\nC) Osaka Jujutsu Academy", 'A'},
            {"Which Jujutsu Kaisen character uses a hammer and nails as their weapon?\nA) Nobara Kugisaki\nB) Maki Zenin\nC) Panda", 'A'},
            {"Which villain is known for creating cursed wombs in Jujutsu Kaisen?\nA) Mahito\nB) Sukuna\nC) Toji Fushiguro", 'A'},
            {"Who is the Saiyan raised on Earth in Dragon Ball Z?\nA) Vegeta\nB) Goku\nC) Broly", 'B'},
            {"What transformation gives Saiyans golden hair and blue eyes?\nA) Ultra Instinct\nB) Super Saiyan\nC) Kaioken", 'B'},
            {"Who is Goku’s main rival and later ally?\nA) Vegeta\nB) Krillin\nC) Piccolo", 'A'},
            {"Which Dragon Ball Z villain destroyed Planet Vegeta?\nA) Cell\nB) Frieza\nC) Majin Buu", 'B'},
            {"Who fuses with Vegeta using the Potara earrings?\nA) Vegito\nB) Gogeta\nC) Gotenks", 'A'},
            {"Which form allows Gohan to defeat Cell?\nA) Super Saiyan 2\nB) Super Saiyan 3\nC) Mystic", 'A'},
            {"What is the name of Goku’s signature energy attack?\nA) Spirit Bomb\nB) Kamehameha\nC) Final Flash", 'B'},
            {"Who trained Goku on King Kai’s planet?\nA) Mr. Popo\nB) King Kai\nC) Kami", 'B'},
            {"Which Dragon Ball Z saga introduced the androids?\nA) Saiyan Saga\nB) Android Saga\nC) Buu Saga", 'B'},
            {"What wish-granting dragon is summoned with all 7 Dragon Balls?\nA) Shenron\nB) Porunga\nC) Bahamut", 'A'},
            {"Who is the ninja who dreams of becoming Hokage in Naruto?\nA) Sasuke Uchiha\nB) Naruto Uzumaki\nC) Kakashi Hatake", 'B'},
            {"Which tailed beast is sealed inside Naruto?\nA) Eight-Tails\nB) Nine-Tails\nC) One-Tail", 'B'},
            {"What is Sasuke Uchiha’s signature dojutsu?\nA) Sharingan\nB) Byakugan\nC) Rinnegan", 'A'},
            {"Who leads Team 7 in Naruto?\nA) Kakashi Hatake\nB) Jiraiya\nC) Minato Namikaze", 'A'},
            {"Which ninja technique allows Naruto to create multiple copies of himself?\nA) Rasengan\nB) Shadow Clone Jutsu\nC) Chidori", 'B'},
            {"Who is known as the Copy Ninja in Naruto?\nA) Orochimaru\nB) Kakashi Hatake\nC) Gaara", 'B'},
            {"What is the name of Naruto’s signature move taught by Jiraiya?\nA) Rasengan\nB) Amaterasu\nC) Summoning Jutsu", 'A'},
            {"Which organization sought to capture the tailed beasts in Naruto?\nA) Akatsuki\nB) Anbu\nC) Root", 'A'},
            {"Who becomes the Sixth Hokage after the Fourth Shinobi War?\nA) Kakashi Hatake\nB) Naruto Uzumaki\nC) Tsunade", 'A'},
            {"Which character controls sand in battle?\nA) Gaara\nB) Kankuro\nC) Shikamaru", 'A'},
            {"Which Marvel movie first introduced Black Panther?\nA) Captain America: Civil War\nB) Black Panther\nC) Avengers: Infinity War", 'A'},
            {"Who directed the 2012 film The Avengers?\nA) Joss Whedon\nB) Zack Snyder\nC) James Gunn", 'A'},
            {"Which villain snapped half the universe out of existence?\nA) Loki\nB) Thanos\nC) Ultron", 'B'},
            {"Who wields Mjolnir besides Thor in the MCU?\nA) Captain America\nB) Iron Man\nC) Vision", 'A'},
            {"Which Marvel superhero is known as the Sorcerer Supreme?\nA) Doctor Strange\nB) Scarlet Witch\nC) Loki", 'A'},
            {"Who sacrifices herself for the Soul Stone in Avengers: Endgame?\nA) Black Widow\nB) Gamora\nC) Nebula", 'A'},
            {"Which DC superhero leads the Justice League?\nA) Superman\nB) Batman\nC) Wonder Woman", 'B'},
            {"In The Dark Knight, who played the Joker?\nA) Jack Nicholson\nB) Heath Ledger\nC) Jared Leto", 'B'},
            {"Which superhero is also known as the Merc with a Mouth?\nA) Deadpool\nB) Deadshot\nC) Wolverine", 'A'},
            {"Which Spider-Man actor starred in Spider-Man: No Way Home alongside two others?\nA) Tom Holland\nB) Tobey Maguire\nC) Andrew Garfield", 'A'},
 };
        for (int i = 0; i < 79; ++i) {
            questions.push_back({
                prewrittenQuestions[i].text,
                prewrittenQuestions[i].correctAnswer
            });
        }

        std::srand(static_cast<unsigned int>(std::time(nullptr)));
    }
};