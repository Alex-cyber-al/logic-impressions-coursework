
import createLogicModule from './logic_core.js';

let logicApp;
let cy;

async function init() {
    const Module = await createLogicModule();
    logicApp = new Module.LogicController();

    cy = cytoscape({
        container: document.getElementById('cy'),
        style: [
            {
                selector: 'node',
                style: {
                    'background-color': '#3b82f6',
                    'label': 'data(label)',
                    'color': '#fff',
                    'text-valign': 'center',
                    'font-size': '14px'
                }
            },
            {
                selector: 'edge',
                style: {
                    'width': 3,
                    'line-color': '#94a3b8',
                    'target-arrow-color': '#94a3b8',
                    'target-arrow-shape': 'triangle',
                    'curve-style': 'bezier'
                }
            }
        ],
        layout: { name: 'grid' }
    });

    setupEventListeners();
}

function setupEventListeners() {
    const input = document.getElementById('expressionInput');
    const parseBtn = document.getElementById('btnParse');


    document.querySelectorAll('.key').forEach(btn => {
        btn.addEventListener('click', (e) => {
            input.value += e.target.innerText;
        });
    });

    parseBtn.addEventListener('click', () => {
        if(!logicApp) return;
        const expr = input.value;

        console.log(logicApp.parseExpression(expr));


        try {
            const rawJson = logicApp.getGraphJson();

            const elements = JSON.parse(rawJson.replace(/, \s*$/, "")); // Фікс коми в кінці
            cy.elements().remove();
            cy.add(elements);
            cy.layout({ name: 'breadthfirst', directed: true, spacingFactor: 1.5 }).run();

            // Демонстрація виконання
            console.log("Mock Eval Result:", logicApp.evaluateMock());
        } catch (e) {
            console.error("Помилка парсингу графа з C++", e);
        }
    });

    document.getElementById('btnClear').addEventListener('click', () => {
        input.value = '';
        cy.elements().remove();
    });
}

init();
