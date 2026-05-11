\
        #include <iostream>
        #include <string>
        #include <vector>
        #include <map>
        #include <memory>
        #include <stack>
        #include <emscripten/bind.h>

        using namespace emscripten;

        // --- Інтерфейс AST ---
        class ILogicNode {
        public:
            virtual ~ILogicNode() = default;
            virtual bool evaluate(const std::map<char, bool>& context) const = 0;
            virtual std::string toString() const = 0;
            virtual std::string toJson(int& idCounter) const = 0;
        };

        // --- Листки (Змінні) ---
        class VariableNode : public ILogicNode {
            char name;
        public:
            explicit VariableNode(char n) : name(n) {}
            bool evaluate(const std::map<char, bool>& context) const override {
                return context.at(name);
            }
            std::string toString() const override { return std::string(1, name); }
            std::string toJson(int& idCounter) const override {
                int myId = idCounter++;
                return "{\"data\": {\"id\": \"n" + std::to_string(myId) + "\", \"label\": \"" + name + "\"}}";
            }
        };

        // --- Вузли (Оператори) ---
        class NotNode : public ILogicNode {
            std::shared_ptr<ILogicNode> operand;
        public:
            explicit NotNode(std::shared_ptr<ILogicNode> op) : operand(op) {}
            bool evaluate(const std::map<char, bool>& context) const override {
                return !operand->evaluate(context);
            }
            std::string toString() const override { return "!" + operand->toString(); }
            std::string toJson(int& idCounter) const override {
                int myId = idCounter++;
                std::string childJson = operand->toJson(idCounter);
                // Спрощена генерація JSON для Cytoscape
                return "{\"data\": {\"id\": \"n" + std::to_string(myId) + "\", \"label\": \"NOT\"}}, " + childJson;
            }
        };

        class BinaryOperatorNode : public ILogicNode {
            char op;
            std::shared_ptr<ILogicNode> left, right;
        public:
            BinaryOperatorNode(char o, std::shared_ptr<ILogicNode> l, std::shared_ptr<ILogicNode> r) 
                : op(o), left(l), right(r) {}

            bool evaluate(const std::map<char, bool>& context) const override {
                if (op == '&') return left->evaluate(context) && right->evaluate(context);
                if (op == '|') return left->evaluate(context) || right->evaluate(context);
                return false;
            }
            std::string toString() const override { 
                return "(" + left->toString() + " " + op + " " + right->toString() + ")"; 
            }
            std::string toJson(int& idCounter) const override {
                int myId = idCounter++;
                std::string lJson = left->toJson(idCounter);
                std::string rJson = right->toJson(idCounter);
                return "{\"data\": {\"id\": \"n" + std::to_string(myId) + "\", \"label\": \"" + std::string(1, op) + "\"}}, " + lJson + ", " + rJson;
            }
        };

        // --- Парсер та API для JS ---
        class LogicController {
            std::shared_ptr<ILogicNode> root;
            std::vector<char> variables;

            // Спрощений алгоритм для створення дерева з інфіксного запису
            // В реальному проєкті тут має бути повноцінний Shunting-yard
            void buildSimpleTree(std::string expr) {
                // Заглушка: жорстко створюємо дерево для прикладу A & (B | !C)
                // Для повноцінного парсера потрібен лексер та алгоритм сортувальної станції
                auto varC = std::make_shared<VariableNode>('C');
                auto notC = std::make_shared<NotNode>(varC);
                auto varB = std::make_shared<VariableNode>('B');
                auto orNode = std::make_shared<BinaryOperatorNode>('|', varB, notC);
                auto varA = std::make_shared<VariableNode>('A');
                root = std::make_shared<BinaryOperatorNode>('&', varA, orNode);

                variables = {'A', 'B', 'C'};
            }

        public:
            LogicController() {}

            std::string parseExpression(std::string expr) {
                buildSimpleTree(expr);
                return "Parsed successfully: " + root->toString();
            }

            std::string getGraphJson() {
                if (!root) return "[]";
                int id = 0;
                std::string nodes = root->toJson(id);
                // Повертаємо масив вузлів (зв'язки опущені для економії місця, вимагають окремої логіки обходу)
                return "[" + nodes + "]"; 
            }

            std::string evaluateMock() {
                if (!root) return "No tree";
                std::map<char, bool> ctx = {{'A', true}, {'B', false}, {'C', true}};
                return root->evaluate(ctx) ? "True" : "False";
            }
        };

        // --- Emscripten Bindings ---
        EMSCRIPTEN_BINDINGS(logic_module) {
            class_<LogicController>("LogicController")
                .constructor<>()
                .function("parseExpression", &LogicController::parseExpression)
                .function("getGraphJson", &LogicController::getGraphJson)
                .function("evaluateMock", &LogicController::evaluateMock);
        }
