const gameContainer = document.getElementById("game-container");
const restartBtn = document.getElementById("restart-btn");

const SIZE = 4;
let board = [];

// Tile colors based on value
const colors = {
  0: "#cdc1b4",
  2: "#eee4da",
  4: "#ede0c8",
  8: "#f2b179",
  16: "#f59563",
  32: "#f67c5f",
  64: "#f65e3b",
  128: "#edcf72",
  256: "#edcc61",
  512: "#edc850",
  1024: "#edc53f",
  2048: "#edc22e",
};

function initBoard() {
  board = Array.from({ length: SIZE }, () => Array(SIZE).fill(0));
  addRandomTile();
  addRandomTile();
  updateBoard();
}

function addRandomTile() {
  const emptyTiles = [];
  for (let i = 0; i < SIZE; i++) {
    for (let j = 0; j < SIZE; j++) {
      if (board[i][j] === 0) emptyTiles.push({ x: i, y: j });
    }
  }
  if (emptyTiles.length === 0) return;
  const { x, y } = emptyTiles[Math.floor(Math.random() * emptyTiles.length)];
  board[x][y] = Math.random() < 0.9 ? 2 : 4;
}

function updateBoard() {
  gameContainer.innerHTML = "";
  for (let i = 0; i < SIZE; i++) {
    for (let j = 0; j < SIZE; j++) {
      const tile = document.createElement("div");
      tile.className = "tile";
      const value = board[i][j];
      tile.textContent = value === 0 ? "" : value;
      tile.style.backgroundColor = colors[value] || "#3c3a32";
      tile.style.color = value <= 4 ? "#776e65" : "#f9f6f2";
      gameContainer.appendChild(tile);
    }
  }
}

function slide(row) {
  let arr = row.filter((v) => v !== 0);
  for (let i = 0; i < arr.length - 1; i++) {
    if (arr[i] === arr[i + 1]) {
      arr[i] *= 2;
      arr[i + 1] = 0;
    }
  }
  arr = arr.filter((v) => v !== 0);
  while (arr.length < SIZE) arr.push(0);
  return arr;
}

function rotateBoard() {
  const newBoard = Array.from({ length: SIZE }, () => Array(SIZE).fill(0));
  for (let i = 0; i < SIZE; i++) {
    for (let j = 0; j < SIZE; j++) {
      newBoard[j][SIZE - 1 - i] = board[i][j];
    }
  }
  board = newBoard;
}

function moveLeft() {
  let oldBoard = JSON.stringify(board);
  for (let i = 0; i < SIZE; i++) {
    board[i] = slide(board[i]);
  }
  if (oldBoard !== JSON.stringify(board)) addRandomTile();
  updateBoard();
  checkGameOver();
}

function moveRight() {
  let oldBoard = JSON.stringify(board);
  for (let i = 0; i < SIZE; i++) {
    board[i].reverse();
    board[i] = slide(board[i]);
    board[i].reverse();
  }
  if (oldBoard !== JSON.stringify(board)) addRandomTile();
  updateBoard();
  checkGameOver();
}

function moveUp() {
  let oldBoard = JSON.stringify(board);
  rotateBoard();
  rotateBoard();
  rotateBoard();
  moveLeft();
  rotateBoard();
  updateBoard();
  checkGameOver();
}

function moveDown() {
  let oldBoard = JSON.stringify(board);
  rotateBoard();
  moveLeft();
  rotateBoard();
  rotateBoard();
  rotateBoard();
  updateBoard();
  checkGameOver();
}

function checkGameOver() {
  for (let i = 0; i < SIZE; i++) {
    for (let j = 0; j < SIZE; j++) {
      if (board[i][j] === 0) return;
      if (j < SIZE - 1 && board[i][j] === board[i][j + 1]) return;
      if (i < SIZE - 1 && board[i][j] === board[i + 1][j]) return;
    }
  }
  setTimeout(() => alert("Game Over!"), 200);
}

document.addEventListener("keydown", (e) => {
  switch (e.key) {
    case "ArrowLeft":
      moveLeft();
      break;
    case "ArrowRight":
      moveRight();
      break;
    case "ArrowUp":
      moveUp();
      break;
    case "ArrowDown":
      moveDown();
      break;
  }
});

restartBtn.addEventListener("click", initBoard);

initBoard();
