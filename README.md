# AirHockey

## :pencil2: Description

The ***airhockey*** is a game where you should play with programmed bot.
This game was written on C# with used the engine [Unity]("https://unity.com").
Platform of the unity project is **WebGL** and the version of unity is ***2021***.
The main topic of this game is made a goal to the enemy bot.

___

## :robot: Bot Working

This algorithm of robot based on two main rules:
+ **Attack** - when puck locate on bot's part of field and the distance is **(>= 4.5f)**.
+ **Protection** - when puck locate on player's part of field or the distance is **(< 4.5f)**.

The bot give the information of distance with player and him. And based on that had the rule of attack or protection.
```csharp
if (Vector2.Distance(transform.position, targetPosition) > 0.1f)
{
	Vector2 newPos = Vector2.MoveTowards(transform.position, targetPosition, speed * Time.deltaTime);
	rb.MovePosition(newPos);
}
if (Mathf.Abs(puck.transform.position.x-myGoalls.transform.position.x) < 4.5f || puck.transform.position.x < 0)
{
	speed = 6f;
	float distanceFromGoalls = 1.5f;

	targetPosition = new Vector2(myGoalls.transform.position.x - distanceFromGoalls, puck.transform.position.y);
}
```
