let players = [];
let currentPlayer = 0;
let timer = 10;
let timerInterval;
let gameOver = false;
function startgame(){
    count = +document.getElementById("players").value;
    players = [];
    for(let i = 0;i < count;i++){
        players.push({
            score: 0,
            rolls: []
        });
    }
    document.getElementById("Start").classList.add("hidden");
    document.getElementById("Game").classList.remove("hidden");
    buildplayers();
    updateturn();
}
function buildplayers(){
    board = document.getElementById("scoreboard");
    board.innerHTML = "";
    for(let i = 0; i < players.length; i++){
        div = document.createElement("div");
        div.className = "playercard";
        div.id = `player${i}`;//template literals
        div.innerHTML = `
            <strong>Player ${i + 1}</strong><br>
            Score: <span id="score${i}">0</span><br><br>
            <button id="btn${i}" onclick="rollDice(${i})">Roll Dice</button>
            <table>
                <thead>
                    <tr><th>Sno</th><th>Roll</th><th>Total</th></tr>
                </thead>
                <tbody id="table${i}"></tbody>
            </table>
        `;
        board.appendChild(div);
    }
}
function updateturn(){
    if(gameOver){
        return;
    }
    let cards = document.getElementsByClassName("playercard");
    for(let i = 0;i < cards.length;i++) {
        cards[i].classList.remove("active");
    }
    for(let i = 0;i < players.length;i++){
        if(i === currentPlayer){
            document.getElementById("btn"+i).disabled = false;
        }else{
            document.getElementById("btn"+i).disabled = true;
        }
    }
    document.getElementById("player" + currentPlayer).classList.add("active");
    document.getElementById("currentturn").innerText ="Player " + (currentPlayer + 1) + "'s Turn";
    startTimer();
}
function startTimer() {
    clearInterval(timerInterval);
    timer = 10;
    document.getElementById("timer").innerText = timer;
    timerInterval = setInterval(() => {
        timer--;
        document.getElementById("timer").innerText = timer;
        if(timer === 0){
            clearInterval(timerInterval);
            rollDice(currentPlayer,true);
        }
    },1000);
}
function rollDice(playerindex) {
    if (gameOver || playerindex !== currentPlayer) 
        return;
    clearInterval(timerInterval);
    roll = Math.floor(Math.random() * 6) + 1;
    document.getElementById("dicedisplay").src = `dice${roll}.png`;
    var player = players[playerindex];
    let newScore = player.score + roll;
    if(newScore <= 10){
        player.score = newScore;    
        player.rolls.push(roll);
    }else{
        player.rolls.push(0);
    }
    document.getElementById(`score${playerindex}`).innerText = player.score;
    row = document.getElementById(`table${playerindex}`).insertRow();
    row.insertCell(0).innerText = player.rolls.length;
    row.insertCell(1).innerText = roll;
    row.insertCell(2).innerText = player.score;
    if(player.score == 10){
        gameOver = true;
        document.getElementById("currentturn").innerText = `Player ${playerindex + 1} Wins!`;
        document.querySelectorAll("button").forEach(b => b.disabled = true);
        return;
    }
    currentPlayer = (currentPlayer + 1) % players.length;
    updateturn();
}