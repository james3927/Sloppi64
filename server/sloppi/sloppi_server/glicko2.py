"""Glicko-2 rating engine (Mark Glickman, 2013) + rank tier mapping."""
from __future__ import annotations

import math
from dataclasses import dataclass

GLICKO2_SCALE = 173.7178
DEFAULT_RATING = 1500.0
DEFAULT_RD = 350.0
DEFAULT_VOLATILITY = 0.06
DEFAULT_TAU = 0.5
EPSILON = 1e-6


@dataclass(frozen=True)
class Glicko2Rating:
    rating: float = DEFAULT_RATING
    rd: float = DEFAULT_RD
    volatility: float = DEFAULT_VOLATILITY


def _g(phi: float) -> float:
    return 1.0 / math.sqrt(1.0 + 3.0 * (phi ** 2) / (math.pi ** 2))


def _e(mu: float, mu_j: float, phi_j: float) -> float:
    return 1.0 / (1.0 + math.exp(-_g(phi_j) * (mu - mu_j)))


def update_rating(
    player: Glicko2Rating,
    outcomes: list[tuple[Glicko2Rating, float]],
    tau: float = DEFAULT_TAU,
) -> Glicko2Rating:
    """Update a player's Glicko-2 rating given a list of (opponent, score) tuples.

    score is 1.0 for a win, 0.5 for a draw, 0.0 for a loss.
    """
    mu = (player.rating - DEFAULT_RATING) / GLICKO2_SCALE
    phi = player.rd / GLICKO2_SCALE
    sigma = player.volatility

    if not outcomes:
        phi_star = math.sqrt(phi ** 2 + sigma ** 2)
        return Glicko2Rating(
            rating=player.rating,
            rd=min(DEFAULT_RD, phi_star * GLICKO2_SCALE),
            volatility=sigma,
        )

    v_inv = 0.0
    delta_sum = 0.0
    for opp, score in outcomes:
        mu_j = (opp.rating - DEFAULT_RATING) / GLICKO2_SCALE
        phi_j = opp.rd / GLICKO2_SCALE
        g_j = _g(phi_j)
        e_j = _e(mu, mu_j, phi_j)
        v_inv += (g_j ** 2) * e_j * (1.0 - e_j)
        delta_sum += g_j * (score - e_j)

    v = 1.0 / v_inv
    delta = v * delta_sum

    # Step 5: Illinois algorithm for new volatility sigma'
    a = math.log(sigma ** 2)

    def f(x: float) -> float:
        ex = math.exp(x)
        num = ex * (delta ** 2 - phi ** 2 - v - ex)
        den = 2.0 * ((phi ** 2 + v + ex) ** 2)
        return (num / den) - ((x - a) / (tau ** 2))

    A = a
    if delta ** 2 > phi ** 2 + v:
        B = math.log(delta ** 2 - phi ** 2 - v)
    else:
        k = 1
        while f(a - k * tau) < 0.0:
            k += 1
        B = a - k * tau

    fA = f(A)
    fB = f(B)
    for _ in range(100):
        if abs(B - A) <= EPSILON:
            break
        C = A + (A - B) * fA / (fB - fA)
        fC = f(C)
        if fC * fB <= 0.0:
            A = B
            fA = fB
        else:
            fA *= 0.5
        B = C
        fB = fC

    sigma_prime = math.exp(A / 2.0)
    phi_star = math.sqrt(phi ** 2 + sigma_prime ** 2)
    phi_prime = 1.0 / math.sqrt(1.0 / (phi_star ** 2) + 1.0 / v)
    mu_prime = mu + (phi_prime ** 2) * delta_sum

    new_rating = max(100.0, GLICKO2_SCALE * mu_prime + DEFAULT_RATING)
    new_rd = max(30.0, min(DEFAULT_RD, GLICKO2_SCALE * phi_prime))
    return Glicko2Rating(rating=new_rating, rd=new_rd, volatility=sigma_prime)


def rank_tier(rating: float, games_played: int) -> str:
    """Maps Glicko-2 rating + placement count to a human-readable tier."""
    if games_played < 5:
        return "Unranked"
    if rating < 1100.0:
        return "Bronze"
    if rating < 1300.0:
        return "Silver"
    if rating < 1500.0:
        return "Gold"
    if rating < 1700.0:
        return "Platinum"
    if rating < 1900.0:
        return "Diamond"
    if rating < 2100.0:
        return "Master"
    return "Grandmaster"
